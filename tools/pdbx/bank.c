/* bank: `pdbx.exe header --bank` — generates compile-ready declaration headers for the project's types from the
 * PDB tables (docs/pdbx.md "header --bank").
 *
 * Key invariants:
 * - Every project class, struct, union and enum is defined at most once across src\ and the bank, in its owning
 *   header (inline functions > same-stem .cpp module > narrowest common header of its readers, with // guess: when
 *   inferred).
 * - Types already defined anywhere under src\ (scanned via sev2rules) are never emitted again; files that already
 *   exist under src\ are never overwritten (what would have been added is reported instead).
 * - Inline functions are declared only (with parameter names from locals.tsv where available), never with bodies.
 * - Compiler-generated members are omitted. Class templates are emitted only when their layout generalises soundly
 *   across their instances; otherwise they are omitted and listed.
 * - Complete dependencies become #include directives (project include roots or SDK headers discovered by bank_sdk.c);
 *   pointer/reference/parameter dependencies become forward declarations with the PDB's class key. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bank_int.h"
#include "pdbx.h"
#include "rules.h"
#include "sev2/config.h"
#include "sev2/fs.h"
#include "sev2/pathmap.h"

/* The 8 include roots of the project's original command lines (AGENTS.md, Toolchain), plus Asura\PC\ which is
 * reached via Asura\PC-CLI\ forwarding headers. */
static const char *const INCLUDE_ROOTS[] = {
    "project\\sniperv2\\workspaces\\sniperv2_pc-cli\\",
    "asura\\independent\\",
    "asura\\pc-cli\\",
    "project\\sniperv2\\game\\independent\\",
    "project\\sniperv2\\game\\pc-cli\\",
    "middleware\\",
    "project\\axon\\",
    "project\\sniperv2\\axon\\",
};

static u64 num(const char *s) {
    u64 v = 0;
    if (*s && !str_parse_u64(s, &v)) v = 0;
    return v;
}

static bool is_ident_start(char c) { return isalpha((unsigned char)c) || c == '_'; }
static bool is_ident_char(char c) { return isalnum((unsigned char)c) || c == '_'; }

static bool is_source_ext(const char *p) {
    const char *e = path_ext(p);
    return str_ieq(e, ".c") || str_ieq(e, ".cpp") || str_ieq(e, ".cc") || str_ieq(e, ".cxx");
}

static bool is_header_ext(const char *p) {
    const char *e = path_ext(p);
    return str_ieq(e, ".h") || str_ieq(e, ".hpp") || str_ieq(e, ".hxx") || str_ieq(e, ".inl");
}

static const char *udt_kw(const char *kind) {
    if (strcmp(kind, "structure") == 0 || strcmp(kind, "interface") == 0) return "struct";
    return kind;
}

/* Last "::" component outside template arguments. */
static const char *last_comp(const char *s) {
    const char *last = s;
    int angle = 0;
    for (const char *q = s; *q; q++) {
        if (*q == '<') angle++;
        else if (*q == '>') angle -= angle > 0;
        else if (!angle && q[0] == ':' && q[1] == ':') last = q + 2;
    }
    return last;
}

/* Strip template argument lists ("A<int>::B<char>" -> "A::B"). */
static char *strip_tmpl_args(const char *s) {
    StrBuf sb = {0};
    int depth = 0;
    for (const char *p = s; *p; p++) {
        if (*p == '<') depth++;
        else if (*p == '>') depth -= depth > 0;
        else if (!depth) sb_putc(&sb, *p);
    }
    return sb_detach(&sb);
}

/* Does `name` represent a function-local type ("Foo::Bar::__l35::...")? */
static bool is_local_type(const char *name) {
    const char *p = strstr(name, "::__l");
    while (p) {
        if (isdigit((unsigned char)p[5])) return true;
        p = strstr(p + 5, "::__l");
    }
    return false;
}

static bool is_unnamed_type(const char *name) {
    return strstr(name, "<unnamed-") != NULL || strstr(name, "<anonymous-") != NULL;
}

static bool is_conversion_op(const char *mname) {
    return str_prefix(mname, "operator ") && !str_prefix(mname + 9, "new") && !str_prefix(mname + 9, "delete");
}

/* ---- Data model ------------------------------------------------------------------------------------------------- */

typedef enum {
    OWN_NONE = 0,
    OWN_SRC,       /* already defined under src\ */
    OWN_INLINE,    /* Tier 1: inline functions in this header */
    OWN_CPP,       /* Tier 2: header named after the .cpp holding out-of-line functions */
    OWN_NARROWEST, /* Tier 3: narrowest header read by every reader (or exact header name match) */
} OwnerTier;

typedef struct {
    char *lower;      /* original PDB path, lower case */
    char *rel_lower;  /* relative to proj_root, lower case */
    char *rel_cased;  /* relative to proj_root, recovered folder + file case */
    char *inc_path;   /* include path relative to include root (with '/'), e.g. "Core/Asura_Handle.h" */
    bool pch;         /* read by the -Yc module */
    bool exists_src;  /* already exists under <root>\src\ */
    char *src_path;   /* existing file path relative to repo root if exists_src */
    u32 nunits;       /* candidate units that read this header */
    u32 nreaders;     /* all modules in files.tsv that read this header */
    i32 pc_partner;   /* for Asura\PC-CLI\X -> index of Asura\PC\X (-1 if none) */
    i32 pccli_partner;/* for Asura\PC\X -> index of Asura\PC-CLI\X (-1 if none) */
    bool selected;    /* requested by --top / --all / <path>... */
    bool pulled_in;   /* added via transitive dependency or PC-CLI/PC pairing */
    U32Vec types;     /* indices into Bank.types owned by this header */
    U32Vec tmpls;     /* indices into Bank.tmpls owned by this header */
} BHdr;

typedef struct {
    char *name;         /* full PDB name, e.g. "Asura_Handle_List" or "Asura_Navigation::PathNode" */
    char *ns;           /* namespace prefix ("Asura_Navigation"), "" if global */
    char *short_name;   /* unqualified name ("PathNode") */
    char *kw;           /* "class", "struct", "union", "enum" */
    U32Vec cands;       /* candidate complete types.tsv rows */
    u32 type_row;       /* chosen canonical types.tsv row */
    bool is_enum;
    bool already_in_src;
    char *src_file;     /* file defining it in src\ if already_in_src */
    i32 owner;          /* index into Bank.hdrs, -1 if unowned */
    OwnerTier tier;
    char *guess_reason; /* NULL when exact (OWN_INLINE or OWN_SRC) */
    U32Vec readers;     /* sorted, unique module indices that reference this type */
    u32 first_line;     /* earliest inline function line in owner header (for ordering) */
    U32Vec nested_types;/* BType indices of nested types? No, nested classes live in members.tsv */
} BType;

typedef struct {
    char *decl;      /* generalized member/base/method/typedef decl */
    char *type_only; /* generalized type without declarator name (for kind_id == 3 dependency extraction) */
    char *access;    /* "public", "protected", "private", or NULL */
    char *comment;   /* optional trailing comment */
    u32 kind_id;     /* 0=base, 1=vbase, 2=nested, 3=member, 4=static, 5=method */
    u32 offset;
    bool has_bitpos;
    u32 bitpos;
} GenEntry;
typedef VEC(GenEntry) GenEntryVec;

typedef struct {
    char *base_name;    /* generic name without <...>, e.g. "Asura_Pair" */
    char *ns;           /* namespace prefix if any */
    char *short_name;   /* unqualified base name */
    char *kw;           /* "class", "struct", "union" */
    U32Vec inst_rows;   /* one canonical types.tsv row per distinct instance */
    StrList inst_names; /* full instance names */
    bool already_in_src;
    char *src_file;
    i32 owner;
    OwnerTier tier;
    char *guess_reason;
    U32Vec readers;
    /* Generalization result */
    bool generalized;
    bool has_explicit_specs; /* 1-instance template emitted as primary fwd + explicit specialization */
    bool has_fwd_arity; /* arity & param kinds are known (for forward declarations even if omitted) */
    char *omit_reason;
    u32 arity;
    bool *is_nontype;      /* per param slot: true if integer/bool non-type param */
    bool *is_bool_nontype; /* per param slot: true if bool non-type param ("true"/"false") */
    char **param_names;    /* "T" or "T1", "T2", "N", ... */
    bool *slot_by_value;   /* per type slot: true if used by value in a data member */
    GenEntryVec bases;
    GenEntryVec entries;
    u32 omitted_methods;
    StrList complete_deps; /* non-param types needed complete */
    StrList fwd_deps;      /* non-param types needed forward-declared */
} BTemplate;

typedef struct {
    Tables *ts;
    const Tsv *m, *f, *g, *l, *t, *mem, *v, *fl;
    const char *root;
    char *src_dir;
    char *proj_root; /* lower case with trailing '\\', e.g. "c:\\sourcecode\\asura_root\\" */
    PathMap paths;
    bool have_paths;
    SdkIndex sdk;

    /* Module files index */
    size_t nmods;
    U32Vec *mod_files;   /* per module: indices into hdrs */
    StrList mod_src;     /* per module: lower-case source path */
    StrMap src_set;      /* lower-case source paths */
    u8 *is_cand_unit;    /* per module: 1 if candidate unit (same criteria as pick.c) */
    u8 *uses_pch;        /* per module: 1 if compiled with -Yu or -Yc */
    u32 n_pch_mods;      /* number of modules using the precompiled header */
    StrMap dir_case;     /* lower dir -> original case dir */

    /* Headers */
    VEC(BHdr) hdrs;
    StrMap hdr_by_lower; /* lower PDB path -> index + 1 */
    StrMap hdr_by_rel;   /* rel_lower -> index + 1 */

    /* All UDT names (for nested vs namespace detection, and class key lookup) */
    StrMap all_udt;      /* exact name -> 1 */
    StrMap udt_kw_map;   /* exact name -> 1=class, 2=struct, 3=union, 4=enum */
    StrMap udt_size_map; /* exact name -> byte size */
    /* Complete nested UDTs keyed by outer UDT name (catches nested types VC9 omits from LF_NESTTYPE). */
    StrMap nested_map;   /* outer_name -> index + 1 into nested_lists */
    VEC(U32Vec) nested_lists;

    /* Existing definitions in src\ */
    RulesTypeDefVec src_defs;
    StrMap src_def_map;  /* type name -> file path (pointer into src_defs) */

    /* Project types & templates */
    VEC(BType) types;
    StrMap type_by_name; /* name -> index + 1 */
    VEC(BTemplate) tmpls;
    StrMap tmpl_by_base; /* base_name -> index + 1 */

    /* Fast lookup for method parameter names: "Class\tMethodLast\tTypeHex" -> functions.tsv row + 1 */
    StrMap func_lookup;
    /* Fast lookup for vtables: "Class" -> primary vtable VA string (pointer into vtables.tsv) */
    StrMap primary_vtable;
    /* Casing dictionary built from all PDB classes and module stems */
    StrMap word_case;    /* lower word -> cased word (heap) */
    StrList cased_names; /* all class names + module stems for prefix/substring case recovery */
    /* Cached virtual method parameter top-level-const bitmasks parsed from existing src\ headers */
    StrMap src_virt_cache; /* "Class\tMethod\tNParams\tIsConst" -> mask + 1 */
    StrMap src_virt_files; /* src_file -> 1 once scanned */
} Bank;

/* ---- Casing helpers --------------------------------------------------------------------------------------------- */

static void learn_dir_case(Bank *b, const char *path) {
    size_t len = strlen(path);
    for (size_t i = 0; i < len; i++) {
        if (path[i] != '\\' || i == 0) continue;
        char *orig = xstrndup(path, i), *low = xstrdup(orig);
        str_lower(low);
        if (!smap_get(&b->dir_case, low)) smap_set(&b->dir_case, low, (u64)(uintptr_t)orig);
        else free(orig);
        free(low);
    }
}

static int word_case_rank(const char *s) {
    bool has_upper = false, has_lower = false;
    for (const char *q = s; *q; q++) {
        if (*q >= 'A' && *q <= 'Z') has_upper = true;
        else if (*q >= 'a' && *q <= 'z') has_lower = true;
    }
    if (has_upper && has_lower) return 3; /* MixedCase (best: e.g. MultiThread, Algorithms) */
    if (has_upper) return strlen(s) <= 4 ? 2 : 1; /* short acronyms (PC, AI, HUD, LOS) > long ALLCAPS */
    return 0;
}

static void learn_words(Bank *b, const char *s) {
    if (!s || !*s) return;
    /* Record '_' / '-' split tokens; prefer MixedCase over ALLCAPS and all-lowercase. */
    const char *p = s;
    while (*p) {
        while (*p == '_' || *p == '-' || *p == ':') p++;
        const char *start = p;
        while (*p && *p != '_' && *p != '-' && *p != ':' && *p != '<') p++;
        if (p > start) {
            char *tok = xstrndup(start, (size_t)(p - start));
            char *low = xstrdup(tok);
            str_lower(low);
            u64 *ex = smap_get(&b->word_case, low);
            int nr = word_case_rank(tok);
            if (!ex) {
                smap_set(&b->word_case, low, (u64)(uintptr_t)tok);
            } else if (nr > word_case_rank((const char *)(uintptr_t)*ex)) {
                free((void *)(uintptr_t)*ex);
                *ex = (u64)(uintptr_t)tok;
            } else {
                free(tok);
            }
            free(low);
        }
        if (*p == '<') break;
    }
}

static char *recover_dir_case(const Bank *b, const char *lower_path) {
    char *dir = path_dirname(lower_path);
    char *work = xstrdup(dir);
    size_t cut = strlen(work);
    char *result = NULL;
    for (;;) {
        u64 *v = smap_get(&b->dir_case, work);
        if (v) {
            result = xprintf("%s%s", (const char *)(uintptr_t)*v, lower_path + cut);
            break;
        }
        char *slash = strrchr(work, '\\');
        if (!slash) break;
        *slash = 0;
        cut = (size_t)(slash - work);
    }
    free(work);
    free(dir);
    return result ? result : xstrdup(lower_path);
}

static char *recover_filename_case(const Bank *b, const BHdr *h) {
    if (h->exists_src && h->src_path) return xstrdup(path_basename(h->src_path));
    const char *base = path_basename(h->lower);
    const char *ext = path_ext(base);
    size_t stem_len = strlen(base) - strlen(ext);
    char *stem = xstrndup(base, stem_len);
    char *hdir = path_dirname(h->lower);

    /* 1. Exact stem match against a module source in the same directory, then any directory. */
    const char *best_mod = NULL;
    for (size_t r = 0; r < b->m->nrows; r++) {
        const char *src = tcell(b->m, r, "source");
        if (!*src) continue;
        const char *sb = path_basename(src);
        size_t sl = strlen(sb) - strlen(path_ext(sb));
        if (sl != stem_len || _strnicmp(sb, stem, stem_len) != 0) continue;
        char *sdir = path_dirname(src);
        bool same_dir = str_ieq(sdir, hdir);
        free(sdir);
        if (same_dir) {
            best_mod = sb;
            break;
        }
        if (!best_mod) best_mod = sb;
    }
    if (best_mod) {
        char *out = xprintf("%.*s%s", (int)stem_len, best_mod, ext);
        free(stem), free(hdir);
        return out;
    }

    /* 2. Exact match or prefix match against classes/templates owned by this header, then all PDB classes. */
    for (size_t i = 0; i < h->types.len; i++) {
        const char *n = b->types.data[h->types.data[i]].short_name;
        if (strlen(n) >= stem_len && _strnicmp(n, stem, stem_len) == 0 &&
            (n[stem_len] == 0 || n[stem_len] == '_')) {
            char *out = xprintf("%.*s%s", (int)stem_len, n, ext);
            free(stem), free(hdir);
            return out;
        }
    }
    for (size_t i = 0; i < h->tmpls.len; i++) {
        const char *n = b->tmpls.data[h->tmpls.data[i]].short_name;
        if (strlen(n) >= stem_len && _strnicmp(n, stem, stem_len) == 0 &&
            (n[stem_len] == 0 || n[stem_len] == '_')) {
            char *out = xprintf("%.*s%s", (int)stem_len, n, ext);
            free(stem), free(hdir);
            return out;
        }
    }
    for (size_t i = 0; i < b->cased_names.len; i++) {
        const char *n = b->cased_names.data[i];
        if (strlen(n) >= stem_len && _strnicmp(n, stem, stem_len) == 0 &&
            (n[stem_len] == 0 || n[stem_len] == '_')) {
            char *out = xprintf("%.*s%s", (int)stem_len, n, ext);
            free(stem), free(hdir);
            return out;
        }
    }

    /* 3. Token-by-token ('_' and '-' separated) lookup in the PDB word-case dictionary. */
    StrBuf sb = {0};
    const char *p = stem;
    while (*p) {
        if (*p == '_' || *p == '-') {
            sb_putc(&sb, *p++);
            continue;
        }
        const char *start = p;
        while (*p && *p != '_' && *p != '-') p++;
        size_t n = (size_t)(p - start);
        char *low = xstrndup(start, n);
        str_lower(low);
        u64 *v = smap_get(&b->word_case, low);
        if (v) {
            sb_puts(&sb, (const char *)(uintptr_t)*v);
        } else {
            /* Try greedy decomposition into known MixedCase words of length >= 4 (e.g. "multithreadtypes" ->
             * "MultiThreadTypes"), avoiding short acronym false matches like "ORI" inside "algorithms". */
            size_t pos = 0;
            while (pos < n) {
                size_t best_len = 0;
                const char *best_w = NULL;
                for (size_t end = n; end >= pos + 4; end--) {
                    char *sub = xstrndup(low + pos, end - pos);
                    u64 *sv = smap_get(&b->word_case, sub);
                    free(sub);
                    if (sv) {
                        const char *cand = (const char *)(uintptr_t)*sv;
                        if (cand[0] >= 'A' && cand[0] <= 'Z' && word_case_rank(cand) == 3) {
                            best_len = end - pos;
                            best_w = cand;
                            break;
                        }
                    }
                }
                if (best_w) {
                    sb_puts(&sb, best_w);
                    pos += best_len;
                } else {
                    if (pos == 0 && low[pos] >= 'a' && low[pos] <= 'z') sb_putc(&sb, (char)(low[pos] - 'a' + 'A'));
                    else sb_putc(&sb, low[pos]);
                    pos++;
                }
            }
        }
        free(low);
    }
    sb_puts(&sb, ext);
    free(stem), free(hdir);
    return sb_detach(&sb);
}

/* Compute the include path relative to one of INCLUDE_ROOTS (or via PC-CLI partner for Asura\PC\). */
static char *compute_include_path(const char *rel_cased, bool has_pccli_partner) {
    char *low = xstrdup(rel_cased);
    str_lower(low);
    const char *sub = rel_cased;
    bool need_pc_prefix = false;
    if (str_prefix(low, "asura\\pc\\")) {
        /* Reached through Asura\PC-CLI\<subpath> when a PC-CLI partner exists, else "../PC/<subpath>" */
        sub = rel_cased + strlen("asura\\pc\\");
        need_pc_prefix = !has_pccli_partner;
    } else {
        for (size_t i = 0; i < COUNTOF(INCLUDE_ROOTS); i++) {
            if (str_prefix(low, INCLUDE_ROOTS[i])) {
                sub = rel_cased + strlen(INCLUDE_ROOTS[i]);
                break;
            }
        }
    }
    free(low);
    char *inc = need_pc_prefix ? xprintf("../PC/%s", sub) : xstrdup(sub);
    for (char *c = inc; *c; c++)
        if (*c == '\\') *c = '/';
    return inc;
}

/* Relative path from Asura\PC-CLI\<subpath> to Asura\PC\<subpath>: "../../PC/<subpath>" (with depth "../"s). */
static char *pccli_forward_target(const char *pc_rel_cased) {
    /* pc_rel_cased starts with "Asura\PC\" */
    const char *sub = pc_rel_cased + strlen("Asura\\PC\\");
    int depth = 1; /* one ".." for PC-CLI itself, plus one per subdirectory in sub */
    for (const char *p = sub; *p; p++)
        if (*p == '\\' || *p == '/') depth++;
    StrBuf sb = {0};
    for (int i = 0; i < depth; i++) sb_puts(&sb, "../");
    sb_puts(&sb, "PC/");
    for (const char *p = sub; *p; p++) sb_putc(&sb, *p == '\\' ? '/' : *p);
    return sb_detach(&sb);
}

/* ---- Type string token extraction (for finding referenced types) ----------------------------------------------- */

static bool is_cpp_keyword_or_prim(const char *s) {
    static const char *const KW[] = {
        "void",     "bool",       "char",     "short",    "int",      "long",      "float",    "double",
        "signed",   "unsigned",   "wchar_t",  "__int8",   "__int16",  "__int32",   "__int64",  "__w64",
        "const",    "volatile",   "mutable",  "static",   "virtual",  "extern",    "inline",   "explicit",
        "struct",   "class",      "union",    "enum",     "typename", "namespace", "typedef",  "operator",
        "public",   "protected",  "private",  "__cdecl",  "__stdcall","__fastcall","__thiscall","__unaligned",
        "true",     "false",      "new",      "delete",   "HRESULT",
    };
    for (size_t i = 0; i < COUNTOF(KW); i++)
        if (strcmp(s, KW[i]) == 0) return true;
    return false;
}

/* Extracts every qualified identifier (e.g. "Asura_Vector_3", "Asura_Chunk_Stream::STREAM_STATE",
 * "Asura_Collection_Vector") appearing in a C++ type/signature string into `out` (deduplicated by `seen` if given). */
static void extract_type_idents(const char *s, StrList *out, StrMap *seen) {
    const char *p = s;
    while (*p) {
        if (!is_ident_start(*p)) {
            p++;
            continue;
        }
        const char *start = p;
        for (;;) {
            while (is_ident_char(*p)) p++;
            if (p[0] == ':' && p[1] == ':' && is_ident_start(p[2])) {
                p += 2;
                continue;
            }
            break;
        }
        char *id = xstrndup(start, (size_t)(p - start));
        if (!is_cpp_keyword_or_prim(id)) {
            if (!seen || !smap_get(seen, id)) {
                if (seen) smap_set(seen, id, 1);
                vec_push(out, id);
            } else {
                free(id);
            }
        } else {
            free(id);
        }
    }
}

/* Split a comma-separated template argument list (inside outermost '<' ... '>') into trimmed argument strings. */
static bool split_template_args(const char *full_name, StrList *args) {
    const char *lt = strchr(full_name, '<');
    if (!lt) return false;
    int depth = 0;
    const char *arg_start = lt + 1;
    for (const char *p = lt; *p; p++) {
        if (*p == '<') depth++;
        else if (*p == '>') {
            depth--;
            if (depth == 0) {
                char *a = xstrndup(arg_start, (size_t)(p - arg_start));
                char *tr = str_trim(a);
                vec_push(args, xstrdup(tr));
                free(a);
                return p[1] == 0; /* must end at the closing '>' (not a nested class like Foo<int>::Bar) */
            }
        } else if (*p == ',' && depth == 1) {
            char *a = xstrndup(arg_start, (size_t)(p - arg_start));
            char *tr = str_trim(a);
            vec_push(args, xstrdup(tr));
            free(a);
            arg_start = p + 1;
        }
    }
    return false;
}

static void add_reader(U32Vec *readers, u32 mod) {
    /* Small linear/sorted append: callers often hit the same mod consecutively. */
    if (readers->len && readers->data[readers->len - 1] == mod) return;
    vec_push(readers, mod);
}

static int cmp_u32(const void *a, const void *b) {
    u32 x = *(const u32 *)a, y = *(const u32 *)b;
    return x < y ? -1 : x > y;
}

static void dedup_u32(U32Vec *v) {
    if (v->len < 2) return;
    qsort(v->data, v->len, sizeof *v->data, cmp_u32);
    size_t w = 1;
    for (size_t i = 1; i < v->len; i++)
        if (v->data[i] != v->data[w - 1]) v->data[w++] = v->data[i];
    v->len = w;
}

/* ---- Stage 1-4: Building the Bank model ------------------------------------------------------------------------ */

static char *compute_proj_root(const Tsv *m, const StrList *srcs) {
    char *root = NULL;
    for (size_t r = 0; r < m->nrows && r < srcs->len; r++) {
        if (!*srcs->data[r] || *tcell(m, r, "library")) continue;
        char *dir = path_dirname(srcs->data[r]);
        if (!root) {
            root = dir;
            continue;
        }
        size_t n = 0;
        while (root[n] && root[n] == dir[n]) n++;
        if (!root[n] && (!dir[n] || dir[n] == '\\')) {
        } else if (!dir[n] && root[n] == '\\') {
            root[n] = 0;
        } else {
            while (n && root[n - 1] != '\\') n--;
            root[n ? n - 1 : 0] = 0;
        }
        free(dir);
    }
    if (!root) return xstrdup("");
    char *with_sep = xprintf("%s\\", root);
    free(root);
    return with_sep;
}

static i32 bank_find_header_by_lower(const Bank *b, const char *lower) {
    u64 *v = smap_get(&b->hdr_by_lower, lower);
    return v ? (i32)(*v - 1) : -1;
}

/* Redirect a paired Asura\PC-CLI\X header to its Asura\PC\X owner (where definitions actually live). */
static i32 canonical_owner_hdr(const Bank *b, i32 hi) {
    if (hi >= 0 && b->hdrs.data[hi].pc_partner >= 0) return b->hdrs.data[hi].pc_partner;
    return hi;
}

/* Map an existing src\ relative file path ("src\Asura\...") back to its BHdr index if it's in files.tsv. */
static i32 hdr_from_src_file(const Bank *b, const char *src_rel) {
    if (!src_rel || !str_iprefix(src_rel, "src\\")) return -1;
    char *rel = xstrdup(src_rel + 4);
    str_lower(rel);
    u64 *v = smap_get(&b->hdr_by_rel, rel);
    free(rel);
    return v ? (i32)(*v - 1) : -1;
}

static void bank_init(Bank *b, Tables *ts) {
    memset(b, 0, sizeof *b);
    b->ts = ts;
    b->m = tables_get(ts, T_MODULES);
    b->f = tables_get(ts, T_FUNCTIONS);
    b->g = tables_get(ts, T_GLOBALS);
    b->l = tables_get(ts, T_LOCALS);
    b->t = tables_get(ts, T_TYPES);
    b->mem = tables_get(ts, T_MEMBERS);
    b->v = tables_get(ts, T_VTABLES);
    b->fl = tables_get(ts, T_FILES);
    b->root = sev2_root();
    b->src_dir = b->root ? path_join(b->root, "src") : xstrdup("src");
    b->have_paths = pathmap_load_default(&b->paths);

    /* Module sources and directory casing */
    b->nmods = b->m->nrows;
    b->mod_files = xcalloc(b->nmods + 1, sizeof *b->mod_files);
    b->is_cand_unit = xcalloc(b->nmods + 1, 1);
    b->uses_pch = xcalloc(b->nmods + 1, 1);
    for (size_t r = 0; r < b->m->nrows; r++) {
        const char *cmd = tcell(b->m, r, "cmd");
        if (strstr(cmd, " -Yu") || strstr(cmd, " -Yc")) {
            b->uses_pch[r] = 1;
            b->n_pch_mods++;
        }
        const char *src = tcell(b->m, r, "source");
        if (*src) {
            learn_dir_case(b, src);
            const char *base = path_basename(src);
            char *stem = xstrndup(base, strlen(base) - strlen(path_ext(base)));
            learn_words(b, stem);
            vec_push(&b->cased_names, stem);
        }
        char *low = xstrdup(src);
        str_lower(low);
        vec_push(&b->mod_src, low);
    }
    /* Fallback module sources for modules without S_ENVBLOCK (e.g. fixture) */
    int fl_mod = tcol(b->fl, "mod"), fl_file = tcol(b->fl, "file");
    for (size_t r = 0; r < b->fl->nrows; r++) {
        u64 mod = num(tsv_cell(b->fl, r, (size_t)fl_mod));
        if (mod >= b->mod_src.len || *b->mod_src.data[mod]) continue;
        const char *file = tsv_cell(b->fl, r, (size_t)fl_file);
        const char *base = path_basename(file), *ext = path_ext(base);
        const char *obj = tcell(b->m, mod, "object");
        size_t stem = strlen(base) - strlen(ext);
        if (!is_source_ext(file)) continue;
        if (strlen(obj) - strlen(path_ext(obj)) != stem || _strnicmp(base, obj, stem) != 0) continue;
        free(b->mod_src.data[mod]);
        b->mod_src.data[mod] = xstrdup(file);
        str_lower(b->mod_src.data[mod]);
    }
    for (size_t i = 0; i < b->mod_src.len; i++)
        if (*b->mod_src.data[i]) smap_set(&b->src_set, b->mod_src.data[i], 1);

    b->proj_root = compute_proj_root(b->m, &b->mod_src);

    /* Candidate units (same criteria as pick.c: non-library, has cmd, source under proj_root, .c/.cpp) */
    u8 *has_item = xcalloc(b->nmods + 1, 1);
    int f_mod = tcol(b->f, "mod"), f_kind = tcol(b->f, "kind");
    for (size_t r = 0; r < b->f->nrows; r++) {
        if (strcmp(tsv_cell(b->f, r, (size_t)f_kind), "thunk") == 0) continue;
        u64 mod = num(tsv_cell(b->f, r, (size_t)f_mod));
        if (mod < b->nmods) has_item[mod] = 1;
    }
    int g_mod = tcol(b->g, "mod"), g_cmod = tcol(b->g, "contrib_mod"), g_func = tcol(b->g, "func_va"),
        g_name = tcol(b->g, "name");
    for (size_t r = 0; r < b->g->nrows; r++) {
        if (*tsv_cell(b->g, r, (size_t)g_func) || !*tsv_cell(b->g, r, (size_t)g_name)) continue;
        const char *gm = tsv_cell(b->g, r, (size_t)g_mod);
        u64 mod = strcmp(gm, "-1") == 0 ? num(tsv_cell(b->g, r, (size_t)g_cmod)) : num(gm);
        if (strcmp(gm, "-1") == 0 && !*tsv_cell(b->g, r, (size_t)g_cmod)) continue;
        if (mod < b->nmods) has_item[mod] = 1;
    }
    for (size_t r = 0; r < b->m->nrows; r++) {
        const char *src = b->mod_src.data[r];
        if (*tcell(b->m, r, "library") || !*tcell(b->m, r, "cmd") || !str_prefix(src, b->proj_root) ||
            !is_source_ext(src) || !has_item[r])
            continue;
        b->is_cand_unit[r] = 1;
    }
    free(has_item);

    /* Scan existing files under src\ for exact on-disk paths and folder casing. */
    StrMap disk_files = {0}; /* rel_lower -> rel_cased (relative to src\) */
    StrList disk_list = {0};
    if (fs_is_dir(b->src_dir) && fs_list_files(b->src_dir, &disk_list)) {
        size_t slen = strlen(b->src_dir);
        for (size_t i = 0; i < disk_list.len; i++) {
            const char *f = disk_list.data[i];
            if (strlen(f) <= slen + 1) continue;
            const char *rel = f + slen + 1;
            char *orig_full = xprintf("%s%s", b->proj_root, rel);
            learn_dir_case(b, orig_full);
            free(orig_full);
            char *low = xstrdup(rel);
            str_lower(low);
            smap_set(&disk_files, low, (u64)(uintptr_t)rel);
            free(low);
        }
    }

    /* Collect all project headers (and external SDK header names) from files.tsv */
    StrMap used_sdk_files = {0};
    for (size_t r = 0; r < b->fl->nrows; r++) {
        u64 mod = num(tsv_cell(b->fl, r, (size_t)fl_mod));
        if (mod >= b->nmods) continue;
        char *low = xstrdup(tsv_cell(b->fl, r, (size_t)fl_file));
        str_lower(low);
        if (!str_prefix(low, b->proj_root)) {
            if (!str_isuffix(low, ".pch") && !str_isuffix(low, ".res") && !is_source_ext(low)) {
                smap_set(&used_sdk_files, path_basename(low), 1);
            }
            free(low);
            continue;
        }
        if (smap_get(&b->src_set, low) || is_source_ext(low) || str_isuffix(low, ".pch") || str_isuffix(low, ".res")) {
            free(low);
            continue;
        }
        u64 *ex = smap_get(&b->hdr_by_lower, low);
        u32 hid;
        if (!ex) {
            hid = (u32)b->hdrs.len;
            BHdr *h = vec_push_zero(&b->hdrs);
            h->lower = low;
            h->rel_lower = xstrdup(low + strlen(b->proj_root));
            h->pc_partner = h->pccli_partner = -1;
            u64 *df = smap_get(&disk_files, h->rel_lower);
            if (df) {
                h->exists_src = true;
                h->src_path = xprintf("src\\%s", (const char *)(uintptr_t)*df);
            }
            smap_set(&b->hdr_by_lower, h->lower, (u64)hid + 1);
            smap_set(&b->hdr_by_rel, h->rel_lower, (u64)hid + 1);
        } else {
            hid = (u32)(*ex - 1);
            free(low);
        }
        vec_push(&b->mod_files[mod], hid);
        b->hdrs.data[hid].nreaders++;
        if (b->is_cand_unit[mod]) b->hdrs.data[hid].nunits++;
    }
    smap_free(&disk_files);
    strlist_free(&disk_list);

    /* Mark PCH headers (read by any -Yc module): every -Yu/-Yc module implicitly reads them! */
    for (size_t r = 0; r < b->m->nrows; r++) {
        if (strstr(tcell(b->m, r, "cmd"), " -Yc") == NULL) continue;
        for (size_t i = 0; i < b->mod_files[r].len; i++) {
            BHdr *ph = &b->hdrs.data[b->mod_files[r].data[i]];
            ph->pch = true;
            if (b->n_pch_mods > ph->nreaders) ph->nreaders = b->n_pch_mods;
        }
    }

    /* Pair Asura\PC-CLI\<subpath> with Asura\PC\<subpath> */
    for (size_t i = 0; i < b->hdrs.len; i++) {
        BHdr *h = &b->hdrs.data[i];
        if (!str_prefix(h->rel_lower, "asura\\pc-cli\\")) continue;
        char *pc_rel = xprintf("asura\\pc\\%s", h->rel_lower + strlen("asura\\pc-cli\\"));
        u64 *v = smap_get(&b->hdr_by_rel, pc_rel);
        free(pc_rel);
        if (v) {
            i32 pid = (i32)(*v - 1);
            h->pc_partner = pid;
            b->hdrs.data[pid].pccli_partner = (i32)i;
        }
    }

    /* Scan src\ for existing type definitions and build SDK index */
    if (fs_is_dir(b->src_dir)) {
        rules_scan_types(b->root, b->src_dir, &b->src_defs);
        for (size_t i = 0; i < b->src_defs.len; i++) {
            smap_set(&b->src_def_map, b->src_defs.data[i].name, (u64)(uintptr_t)b->src_defs.data[i].file);
        }
    }
    sdk_index_build(&b->sdk, &used_sdk_files);
    smap_free(&used_sdk_files);

    /* Primary vtables map */
    int v_cls = tcol(b->v, "class"), v_slot = tcol(b->v, "slot"), v_for = tcol(b->v, "for_class"),
        v_va = tcol(b->v, "va");
    for (size_t r = 0; r < b->v->nrows; r++) {
        if (strcmp(tsv_cell(b->v, r, (size_t)v_slot), "0") != 0 || *tsv_cell(b->v, r, (size_t)v_for)) continue;
        const char *cls = tsv_cell(b->v, r, (size_t)v_cls);
        if (!smap_get(&b->primary_vtable, cls))
            smap_set(&b->primary_vtable, cls, (u64)(uintptr_t)tsv_cell(b->v, r, (size_t)v_va));
    }

    /* Pass 1 over types.tsv: record all UDT names & class keys & sizes */
    int t_kind = tcol(b->t, "kind"), t_name = tcol(b->t, "name"), t_fwd = tcol(b->t, "fwdref"),
        t_size = tcol(b->t, "size");
    for (size_t r = 0; r < b->t->nrows; r++) {
        const char *kind = tsv_cell(b->t, r, (size_t)t_kind);
        if (!is_udt_kind(kind)) continue;
        const char *name = tsv_cell(b->t, r, (size_t)t_name);
        smap_set(&b->all_udt, name, 1);
        u64 kw_id = strcmp(kind, "class") == 0 ? 1 : strcmp(kind, "union") == 0 ? 3 : strcmp(kind, "enum") == 0 ? 4 : 2;
        if (strcmp(tsv_cell(b->t, r, (size_t)t_fwd), "0") == 0) {
            smap_set(&b->udt_kw_map, name, kw_id);
            smap_set(&b->udt_size_map, name, num(tsv_cell(b->t, r, (size_t)t_size)));
        } else if (!smap_get(&b->udt_kw_map, name)) {
            smap_set(&b->udt_kw_map, name, kw_id);
        }
    }

    /* Pass 2 over types.tsv: collect top-level project types and template families */
    StrMap tmpl_inst_seen = {0}; /* instance name -> row + 1 (keep latest complete def per instance) */
    for (size_t r = 0; r < b->t->nrows; r++) {
        const char *kind = tsv_cell(b->t, r, (size_t)t_kind);
        if (!is_udt_kind(kind) || strcmp(tsv_cell(b->t, r, (size_t)t_fwd), "0") != 0) continue;
        const char *name = tsv_cell(b->t, r, (size_t)t_name);
        if (is_local_type(name) || is_unnamed_type(name)) continue;
        if (sdk_index_lookup(&b->sdk, name) != NULL) continue;

        /* Skip nested types inside another UDT (class/struct/union); record them in nested_map so emit_udt and
         * generalize_template emit them even when VC9 omits LF_NESTTYPE. Keep namespace-scoped types. */
        const char *last = last_comp(name);
        if (last > name) {
            char *parent = xstrndup(name, (size_t)(last - name - 2));
            bool parent_is_udt = smap_get(&b->all_udt, parent) != NULL || strchr(parent, '<') != NULL;
            if (parent_is_udt) {
                u64 *ni = smap_get(&b->nested_map, parent);
                U32Vec *lst;
                if (!ni) {
                    smap_set(&b->nested_map, parent, (u64)b->nested_lists.len + 1);
                    lst = vec_push_zero(&b->nested_lists);
                } else {
                    lst = &b->nested_lists.data[*ni - 1];
                }
                /* Keep latest complete definition per nested child name */
                bool replaced = false;
                for (size_t k = 0; k < lst->len; k++) {
                    if (strcmp(tcell(b->t, lst->data[k], "name"), name) == 0) {
                        lst->data[k] = (u32)r;
                        replaced = true;
                        break;
                    }
                }
                if (!replaced) vec_push(lst, (u32)r);
                free(parent);
                continue;
            }
            free(parent);
        }

        if (strchr(name, '<')) {
            /* Template instance: skip if it's a nested type of a template (already skipped above) */
            StrList args = {0};
            bool ok_args = split_template_args(name, &args);
            strlist_free(&args);
            if (!ok_args) continue;
            smap_set(&tmpl_inst_seen, name, (u64)r + 1);
            continue;
        }

        /* Non-template top-level project type */
        u64 *ex = smap_get(&b->type_by_name, name);
        BType *bt;
        if (!ex) {
            u32 id = (u32)b->types.len;
            bt = vec_push_zero(&b->types);
            bt->name = xstrdup(name);
            bt->short_name = xstrdup(last);
            bt->ns = last > name ? xstrndup(name, (size_t)(last - name - 2)) : xstrdup("");
            bt->kw = xstrdup(udt_kw(kind));
            bt->is_enum = strcmp(kind, "enum") == 0;
            bt->owner = -1;
            u64 *sf = smap_get(&b->src_def_map, name);
            if (sf) {
                bt->already_in_src = true;
                bt->src_file = xstrdup((const char *)(uintptr_t)*sf);
                bt->tier = OWN_SRC;
                bt->owner = canonical_owner_hdr(b, hdr_from_src_file(b, bt->src_file));
            }
            smap_set(&b->type_by_name, bt->name, (u64)id + 1);
            learn_words(b, bt->short_name);
            vec_push(&b->cased_names, xstrdup(bt->short_name));
        } else {
            bt = &b->types.data[*ex - 1];
        }
        vec_push(&bt->cands, (u32)r);
        bt->type_row = (u32)r; /* default to latest complete definition */
    }

    /* Group collected template instances by base name */
    for (size_t i = 0; i < tmpl_inst_seen.cap; i++) {
        if (!tmpl_inst_seen.slots[i].key) continue;
        const char *iname = tmpl_inst_seen.slots[i].key;
        u32 row = (u32)(tmpl_inst_seen.slots[i].value - 1);
        const char *lt = strchr(iname, '<');
        char *base = xstrndup(iname, (size_t)(lt - iname));
        if (sdk_index_lookup(&b->sdk, base) != NULL) {
            free(base);
            continue;
        }
        u64 *ex = smap_get(&b->tmpl_by_base, base);
        BTemplate *bt;
        if (!ex) {
            u32 id = (u32)b->tmpls.len;
            bt = vec_push_zero(&b->tmpls);
            bt->base_name = base;
            const char *last = last_comp(base);
            bt->short_name = xstrdup(last);
            bt->ns = last > base ? xstrndup(base, (size_t)(last - base - 2)) : xstrdup("");
            bt->kw = xstrdup(udt_kw(tcell(b->t, row, "kind")));
            bt->owner = -1;
            u64 *sf = smap_get(&b->src_def_map, base);
            if (sf) {
                bt->already_in_src = true;
                bt->src_file = xstrdup((const char *)(uintptr_t)*sf);
                bt->tier = OWN_SRC;
                bt->owner = canonical_owner_hdr(b, hdr_from_src_file(b, bt->src_file));
            }
            smap_set(&b->tmpl_by_base, bt->base_name, (u64)id + 1);
            learn_words(b, bt->short_name);
            vec_push(&b->cased_names, xstrdup(bt->short_name));
        } else {
            free(base);
            bt = &b->tmpls.data[*ex - 1];
        }
        vec_push(&bt->inst_rows, row);
        vec_push(&bt->inst_names, xstrdup(iname));
    }
    smap_free(&tmpl_inst_seen);
}

/* Record that module `mod` references every type/template name found in `text`. */
static void record_readers_from_text(Bank *b, u32 mod, const char *text) {
    if (!text || !*text || mod >= b->nmods) return;
    StrList ids = {0};
    extract_type_idents(text, &ids, NULL);
    for (size_t i = 0; i < ids.len; i++) {
        const char *id = ids.data[i];
        /* Check full id, and also outer class if id is Outer::Inner */
        for (int pass = 0; pass < 2; pass++) {
            char *q = NULL;
            const char *key = id;
            if (pass == 1) {
                const char *col = strstr(id, "::");
                if (!col) break;
                /* Strip last "::comp" */
                const char *last = last_comp(id);
                if (last == id) break;
                q = xstrndup(id, (size_t)(last - id - 2));
                key = q;
            }
            u64 *ti = smap_get(&b->type_by_name, key);
            if (ti) add_reader(&b->types.data[*ti - 1].readers, mod);
            u64 *tmi = smap_get(&b->tmpl_by_base, key);
            if (tmi) add_reader(&b->tmpls.data[*tmi - 1].readers, mod);
            free(q);
            if (ti || tmi) break;
        }
    }
    strlist_free(&ids);
}

/* Count how many functions of `frows` a candidate types.tsv row declares. */
static u32 count_declared_funcs(const Bank *b, u32 type_row, const U32Vec *frows) {
    const char *ti = tcell(b->t, type_row, "ti_hex");
    u32 first, n, hits = 0;
    group_rows(b->mem, tcol(b->mem, "owner_ti_hex"), ti, &first, &n);
    StrMap keys = {0};
    for (u32 i = first; i < first + n; i++) {
        const char *kind = tcell(b->mem, i, "kind");
        if (strcmp(kind, "method") && strcmp(kind, "onemethod")) continue;
        char *key = xprintf("%s\t%s", tcell(b->mem, i, "type_hex"), tcell(b->mem, i, "name"));
        smap_set(&keys, key, 1);
        free(key);
    }
    for (size_t k = 0; k < frows->len; k++) {
        const char *fn = last_comp(tcell(b->f, frows->data[k], "name"));
        char *key = xprintf("%s\t%s", tcell(b->f, frows->data[k], "type_hex"), fn);
        if (smap_get(&keys, key)) hits++;
        free(key);
    }
    smap_free(&keys);
    return hits;
}

/* Map a class name (possibly nested like Outer::Inner) to its top-level BType index, or -1. */
static i32 top_type_of_class(const Bank *b, const char *cls) {
    if (!cls || !*cls || strchr(cls, '<')) return -1;
    char *cur = xstrdup(cls);
    for (;;) {
        u64 *v = smap_get(&b->type_by_name, cur);
        if (v) {
            free(cur);
            return (i32)(*v - 1);
        }
        const char *last = last_comp(cur);
        if (last == cur) break;
        cur[last - cur - 2] = 0;
    }
    free(cur);
    return -1;
}

static i32 top_tmpl_of_class(const Bank *b, const char *cls) {
    if (!cls || !*cls || !strchr(cls, '<')) return -1;
    const char *lt = strchr(cls, '<');
    char *base = xstrndup(cls, (size_t)(lt - cls));
    u64 *v = smap_get(&b->tmpl_by_base, base);
    free(base);
    return v ? (i32)(*v - 1) : -1;
}

/* Find the best header matching a .cpp module source stem ("Asura_Foo.cpp" -> "asura_foo.h"). */
static i32 find_header_for_cpp(const Bank *b, u32 mod_row) {
    const char *src = b->mod_src.data[mod_row];
    if (!*src) return -1;
    const char *sb = path_basename(src);
    size_t stem_len = strlen(sb) - strlen(path_ext(sb));
    char *sdir = path_dirname(src);
    i32 best_same_dir = -1, best_read = -1, best_any = -1;

    /* Set of headers read by this module */
    U32Map mod_read = {0};
    for (size_t i = 0; i < b->mod_files[mod_row].len; i++) umap_set(&mod_read, b->mod_files[mod_row].data[i], 1);

    for (size_t hi = 0; hi < b->hdrs.len; hi++) {
        const BHdr *h = &b->hdrs.data[hi];
        if (h->pc_partner >= 0) continue; /* prefer the PC header over the PC-CLI wrapper */
        const char *hb = path_basename(h->lower);
        size_t hstem = strlen(hb) - strlen(path_ext(hb));
        if (hstem != stem_len || _strnicmp(hb, sb, stem_len) != 0) continue;
        char *hdir = path_dirname(h->lower);
        bool same_dir = str_ieq(hdir, sdir);
        free(hdir);
        if (same_dir && best_same_dir < 0) best_same_dir = (i32)hi;
        if (umap_get(&mod_read, (u32)hi) && best_read < 0) best_read = (i32)hi;
        if (best_any < 0) best_any = (i32)hi;
    }
    umap_free(&mod_read);
    free(sdir);
    if (best_same_dir >= 0) return best_same_dir;
    if (best_read >= 0) return best_read;
    return best_any;
}

static size_t common_prefix_ilen(const char *a, const char *b) {
    size_t n = 0;
    while (a[n] && b[n] && tolower((unsigned char)a[n]) == tolower((unsigned char)b[n])) n++;
    return n;
}

/* Pick the narrowest header read by every module in `readers` (Tier 3), or exact name match. */
static i32 pick_narrowest_header(const Bank *b, const char *type_name, const U32Vec *readers, u32 *out_nreaders,
                                 char **out_reason) {
    const char *short_name = last_comp(type_name);
    size_t sn_len = strlen(short_name);

    /* Filter readers to those that actually have files.tsv rows */
    U32Vec valid = {0};
    for (size_t i = 0; i < readers->len; i++) {
        u32 m = readers->data[i];
        if (m < b->nmods && b->mod_files[m].len) vec_push(&valid, m);
    }

    if (!valid.len) {
        /* No readers in functions/locals/globals: only assign if a header is named exactly after the type. */
        for (size_t hi = 0; hi < b->hdrs.len; hi++) {
            const BHdr *h = &b->hdrs.data[hi];
            if (h->pc_partner >= 0) continue;
            const char *hb = path_basename(h->lower);
            size_t hstem = strlen(hb) - strlen(path_ext(hb));
            if (hstem == sn_len && _strnicmp(hb, short_name, sn_len) == 0) {
                *out_nreaders = h->nreaders;
                *out_reason = xstrdup("named after this header");
                vec_free(&valid);
                return (i32)hi;
            }
        }
        vec_free(&valid);
        return -1;
    }

    u32 *cnt = xcalloc(b->hdrs.len + 1, sizeof *cnt);
    u32 n_pch_valid = 0;
    for (size_t i = 0; i < valid.len; i++) {
        u32 m = valid.data[i];
        if (b->uses_pch[m]) n_pch_valid++;
        const U32Vec *fl = &b->mod_files[m];
        for (size_t j = 0; j < fl->len; j++) cnt[fl->data[j]]++;
    }
    /* Every module compiled with -Yu/-Yc implicitly reads every PCH header. */
    if (n_pch_valid == valid.len) {
        for (size_t hi = 0; hi < b->hdrs.len; hi++)
            if (b->hdrs.data[hi].pch) cnt[hi] = (u32)valid.len;
    }

    /* Check exact name match among common headers first, or narrowest common header overall. */
    i32 best = -1;
    u32 best_readers = UINT32_MAX;
    size_t best_pref = 0;
    bool best_exact = false;
    for (size_t hi = 0; hi < b->hdrs.len; hi++) {
        const BHdr *h = &b->hdrs.data[hi];
        if (h->pc_partner >= 0 || cnt[hi] != valid.len) continue;
        const char *hb = path_basename(h->lower);
        size_t hstem = strlen(hb) - strlen(path_ext(hb));
        bool exact = hstem == sn_len && _strnicmp(hb, short_name, sn_len) == 0;
        size_t pref = common_prefix_ilen(hb, short_name);
        if (pref > hstem) pref = hstem;
        bool better = false;
        if (best < 0) better = true;
        else if (h->nreaders < best_readers) better = true;
        else if (h->nreaders == best_readers) {
            if (exact != best_exact) better = exact;
            else if (pref != best_pref) better = pref > best_pref;
            else if (h->pch != b->hdrs.data[best].pch) better = !h->pch;
            else better = strcmp(h->lower, b->hdrs.data[best].lower) < 0;
        }
        if (better) {
            best = (i32)hi;
            best_readers = h->nreaders;
            best_pref = pref;
            best_exact = exact;
        }
    }
    free(cnt);
    if (best >= 0) {
        *out_nreaders = best_readers;
        if (best_exact)
            *out_reason = xprintf("named after this header; read by %zu modules (%u readers)", valid.len, best_readers);
        else
            *out_reason = xprintf("read by %zu modules; narrowest common header (%u readers)", valid.len, best_readers);
    }
    vec_free(&valid);
    return best;
}

typedef struct {
    i32 hdr;
    u32 count;
    u32 min_line;
} HdrHit;
typedef VEC(HdrHit) HdrHitVec;

static void add_hdr_hit(HdrHitVec *v, i32 hdr, u32 line) {
    for (size_t i = 0; i < v->len; i++) {
        if (v->data[i].hdr == hdr) {
            v->data[i].count++;
            if (line && (!v->data[i].min_line || line < v->data[i].min_line)) v->data[i].min_line = line;
            return;
        }
    }
    HdrHit h = {hdr, 1, line};
    vec_push(v, h);
}

/* Choose the single best Tier-1 header when a type has inline functions in >1 header (e.g. Asura_Maths.h vs
 * Asura_PlatformMaths.h: prefer Independent over PC, then more readers, then more inline functions). */
static i32 pick_best_inline_hdr(const Bank *b, const HdrHitVec *hits, u32 *out_min_line) {
    if (!hits->len) return -1;
    size_t best = 0;
    for (size_t i = 1; i < hits->len; i++) {
        const BHdr *ha = &b->hdrs.data[hits->data[best].hdr];
        const BHdr *hb = &b->hdrs.data[hits->data[i].hdr];
        bool a_ind = str_prefix(ha->rel_lower, "asura\\independent\\");
        bool b_ind = str_prefix(hb->rel_lower, "asura\\independent\\");
        bool better = false;
        if (a_ind != b_ind) better = b_ind;
        else if (hb->nreaders != ha->nreaders) better = hb->nreaders > ha->nreaders;
        else if (hits->data[i].count != hits->data[best].count) better = hits->data[i].count > hits->data[best].count;
        else better = strcmp(hb->lower, ha->lower) < 0;
        if (better) best = i;
    }
    if (out_min_line) *out_min_line = hits->data[best].min_line;
    return hits->data[best].hdr;
}

static void bank_resolve_owners(Bank *b) {
    /* Per-type and per-template inline header hits, out-of-line .cpp hits, and all functions (for canonical def) */
    HdrHitVec *t_inl = xcalloc(b->types.len + 1, sizeof *t_inl);
    HdrHitVec *t_cpp = xcalloc(b->types.len + 1, sizeof *t_cpp);
    U32Vec *t_funcs = xcalloc(b->types.len + 1, sizeof *t_funcs);
    HdrHitVec *tm_inl = xcalloc(b->tmpls.len + 1, sizeof *tm_inl);
    HdrHitVec *tm_cpp = xcalloc(b->tmpls.len + 1, sizeof *tm_cpp);

    /* func_va -> mod for locals.tsv join */
    U32Map func_mod = {0};

    int f_va = tcol(b->f, "va"), f_kind = tcol(b->f, "kind"), f_name = tcol(b->f, "name"), f_mod = tcol(b->f, "mod"),
        f_file = tcol(b->f, "file"), f_line = tcol(b->f, "line"), f_type = tcol(b->f, "type_hex"),
        f_sig = tcol(b->f, "sig"), f_cls = tcol(b->f, "class");

    for (size_t r = 0; r < b->f->nrows; r++) {
        if (strcmp(tsv_cell(b->f, r, (size_t)f_kind), "thunk") == 0) continue;
        u32 va = (u32)num(tsv_cell(b->f, r, (size_t)f_va));
        u32 mod = (u32)num(tsv_cell(b->f, r, (size_t)f_mod));
        umap_set(&func_mod, va, mod);

        const char *name = tsv_cell(b->f, r, (size_t)f_name);
        const char *cls = tsv_cell(b->f, r, (size_t)f_cls);
        const char *file = tsv_cell(b->f, r, (size_t)f_file);
        const char *sig = tsv_cell(b->f, r, (size_t)f_sig);

        /* Record direct readers from signature & class */
        record_readers_from_text(b, mod, sig);
        if (*cls) record_readers_from_text(b, mod, cls);

        if (strchr(name, '`')) continue;

        /* Method lookup for parameter names */
        if (*cls && !strchr(cls, '<')) {
            const char *last = last_comp(name);
            char *key = xprintf("%s\t%s\t%s", cls, last, tsv_cell(b->f, r, (size_t)f_type));
            if (!smap_get(&b->func_lookup, key)) smap_set(&b->func_lookup, key, (u64)r + 1);
            free(key);
        }

        if (!*cls || !*file) continue;
        char *low = xstrdup(file);
        str_lower(low);
        bool is_hdr = is_header_ext(low) && !smap_get(&b->src_set, low);
        i32 hi = is_hdr ? canonical_owner_hdr(b, bank_find_header_by_lower(b, low)) : -1;
        u32 line = (u32)num(tsv_cell(b->f, r, (size_t)f_line));

        i32 tid = top_type_of_class(b, cls);
        if (tid >= 0) {
            vec_push(&t_funcs[tid], (u32)r);
            if (hi >= 0) add_hdr_hit(&t_inl[tid], hi, line);
            else if (mod < b->nmods && str_ieq(low, b->mod_src.data[mod])) add_hdr_hit(&t_cpp[tid], (i32)mod, line);
        } else {
            i32 tmid = top_tmpl_of_class(b, cls);
            if (tmid >= 0) {
                if (hi >= 0) add_hdr_hit(&tm_inl[tmid], hi, line);
                else if (mod < b->nmods && str_ieq(low, b->mod_src.data[mod]))
                    add_hdr_hit(&tm_cpp[tmid], (i32)mod, line);
            }
        }
        free(low);
    }

    /* Direct readers from globals.tsv */
    int g_mod = tcol(b->g, "mod"), g_cmod = tcol(b->g, "contrib_mod"), g_tname = tcol(b->g, "type_name");
    for (size_t r = 0; r < b->g->nrows; r++) {
        const char *gm = tsv_cell(b->g, r, (size_t)g_mod);
        u32 mod = strcmp(gm, "-1") == 0 ? (u32)num(tsv_cell(b->g, r, (size_t)g_cmod)) : (u32)num(gm);
        if (strcmp(gm, "-1") == 0 && !*tsv_cell(b->g, r, (size_t)g_cmod)) continue;
        record_readers_from_text(b, mod, tsv_cell(b->g, r, (size_t)g_tname));
    }

    /* Direct readers from locals.tsv */
    int l_fva = tcol(b->l, "func_va"), l_tname = tcol(b->l, "type_name");
    u32 last_va = 0, last_mod = UINT32_MAX;
    for (size_t r = 0; r < b->l->nrows; r++) {
        const char *tn = tsv_cell(b->l, r, (size_t)l_tname);
        if (!*tn) continue;
        u32 va = (u32)num(tsv_cell(b->l, r, (size_t)l_fva));
        if (va != last_va) {
            last_va = va;
            u64 *mv = umap_get(&func_mod, va);
            last_mod = mv ? (u32)*mv : UINT32_MAX;
        }
        if (last_mod < b->nmods) record_readers_from_text(b, last_mod, tn);
    }
    umap_free(&func_mod);

    /* Deduplicate direct readers */
    for (size_t i = 0; i < b->types.len; i++) dedup_u32(&b->types.data[i].readers);
    for (size_t i = 0; i < b->tmpls.len; i++) dedup_u32(&b->tmpls.data[i].readers);

    /* Tier 1 & Tier 2 for non-template types */
    for (size_t i = 0; i < b->types.len; i++) {
        BType *bt = &b->types.data[i];
        if (bt->already_in_src) continue;
        if (t_inl[i].len) {
            bt->owner = pick_best_inline_hdr(b, &t_inl[i], &bt->first_line);
            bt->tier = OWN_INLINE;
        } else if (t_cpp[i].len) {
            /* Pick the .cpp module with the most out-of-line functions */
            size_t best = 0;
            for (size_t k = 1; k < t_cpp[i].len; k++)
                if (t_cpp[i].data[k].count > t_cpp[i].data[best].count) best = k;
            u32 mod_row = (u32)t_cpp[i].data[best].hdr;
            i32 hi = find_header_for_cpp(b, mod_row);
            if (hi >= 0) {
                bt->owner = hi;
                bt->tier = OWN_CPP;
                const char *msrc = tcell(b->m, mod_row, "source");
                if (!*msrc) msrc = b->mod_src.data[mod_row];
                bt->guess_reason =
                    xprintf("out-of-line functions in %s (%u)", path_basename(msrc), t_cpp[i].data[best].count);
            }
        }
    }

    /* Tier 1 & Tier 2 for templates */
    for (size_t i = 0; i < b->tmpls.len; i++) {
        BTemplate *tm = &b->tmpls.data[i];
        if (tm->already_in_src) continue;
        if (tm_inl[i].len) {
            tm->owner = pick_best_inline_hdr(b, &tm_inl[i], NULL);
            tm->tier = OWN_INLINE;
        } else if (tm_cpp[i].len) {
            size_t best = 0;
            for (size_t k = 1; k < tm_cpp[i].len; k++)
                if (tm_cpp[i].data[k].count > tm_cpp[i].data[best].count) best = k;
            u32 mod_row = (u32)tm_cpp[i].data[best].hdr;
            i32 hi = find_header_for_cpp(b, mod_row);
            if (hi >= 0) {
                tm->owner = hi;
                tm->tier = OWN_CPP;
                const char *msrc = tcell(b->m, mod_row, "source");
                if (!*msrc) msrc = b->mod_src.data[mod_row];
                tm->guess_reason =
                    xprintf("out-of-line functions in %s (%u)", path_basename(msrc), tm_cpp[i].data[best].count);
            }
        }
    }

    /* Build per-header reader module lists so that when an owned type U (in header HU) requires an unowned type T
     * complete (base, by-value member or enum), every module reading HU is added to T's readers: this guarantees
     * Tier 3 picks a header read by every reader of HU (breaking include cycles like ControlMapping). */
    U32Vec *hdr_mods = xcalloc(b->hdrs.len + 1, sizeof *hdr_mods);
    for (size_t mod = 0; mod < b->nmods; mod++) {
        for (size_t j = 0; j < b->mod_files[mod].len; j++) vec_push(&hdr_mods[b->mod_files[mod].data[j]], (u32)mod);
    }

    /* Propagate readers from referencing types (3 passes). */
    for (int pass = 0; pass < 3; pass++) {
        for (size_t i = 0; i < b->types.len; i++) {
            const BType *u = &b->types.data[i];
            if (!u->readers.len && u->owner < 0) continue;
            const char *ti = tcell(b->t, u->type_row, "ti_hex");
            u32 first, n;
            group_rows(b->mem, tcol(b->mem, "owner_ti_hex"), ti, &first, &n);
            StrMap seen = {0};
            StrList ids = {0};
            for (u32 r = first; r < first + n; r++) {
                const char *mk = tcell(b->mem, r, "kind");
                bool is_complete_use = strcmp(mk, "base") == 0 || strcmp(mk, "vbase") == 0 ||
                                       (strcmp(mk, "member") == 0 && !strchr(tcell(b->mem, r, "type_name"), '*') &&
                                        !strchr(tcell(b->mem, r, "type_name"), '&'));
                StrList rids = {0};
                extract_type_idents(tcell(b->mem, r, "type_name"), &rids, NULL);
                extract_type_idents(tcell(b->mem, r, "decl"), &rids, NULL);
                for (size_t k = 0; k < rids.len; k++) {
                    u64 *v = smap_get(&b->type_by_name, rids.data[k]);
                    if (v) {
                        BType *dep = &b->types.data[*v - 1];
                        if (dep->owner < 0 && !dep->already_in_src) {
                            /* If U has a confirmed non-PCH owner HU and needs dep complete (or dep is an enum),
                             * every module reading HU must read dep's header too! */
                            if (u->owner >= 0 && !b->hdrs.data[u->owner].pch && (is_complete_use || dep->is_enum)) {
                                const U32Vec *hm = &hdr_mods[u->owner];
                                for (size_t m = 0; m < hm->len; m++) vec_push(&dep->readers, hm->data[m]);
                            } else if (!dep->readers.len) {
                                for (size_t m = 0; m < u->readers.len; m++) vec_push(&dep->readers, u->readers.data[m]);
                            }
                        }
                    }
                    u64 *tv = smap_get(&b->tmpl_by_base, rids.data[k]);
                    if (tv) {
                        BTemplate *dep = &b->tmpls.data[*tv - 1];
                        if (dep->owner < 0 && !dep->already_in_src) {
                            if (u->owner >= 0 && !b->hdrs.data[u->owner].pch && is_complete_use) {
                                const U32Vec *hm = &hdr_mods[u->owner];
                                for (size_t m = 0; m < hm->len; m++) vec_push(&dep->readers, hm->data[m]);
                            } else if (!dep->readers.len) {
                                for (size_t m = 0; m < u->readers.len; m++) vec_push(&dep->readers, u->readers.data[m]);
                            }
                        }
                    }
                }
                strlist_free(&rids);
            }
            strlist_free(&ids);
            smap_free(&seen);
        }
        for (size_t i = 0; i < b->types.len; i++) dedup_u32(&b->types.data[i].readers);
        for (size_t i = 0; i < b->tmpls.len; i++) dedup_u32(&b->tmpls.data[i].readers);
    }
    for (size_t hi = 0; hi < b->hdrs.len; hi++) vec_free(&hdr_mods[hi]);
    free(hdr_mods);

    /* Tier 3: narrowest common header for remaining types & templates.
     * Skip unit-private classes (those whose methods live in a single .cpp with no matching .h and <= 1 reader,
     * such as unit-test classes defined inside .cpp files). */
    for (size_t i = 0; i < b->types.len; i++) {
        BType *bt = &b->types.data[i];
        if (bt->already_in_src || bt->owner >= 0) continue;
        if (t_cpp[i].len > 0 && bt->readers.len <= 1) continue;
        u32 nr = 0;
        char *reason = NULL;
        i32 hi = pick_narrowest_header(b, bt->name, &bt->readers, &nr, &reason);
        if (hi >= 0) {
            bt->owner = hi;
            bt->tier = OWN_NARROWEST;
            bt->guess_reason = reason;
        }
    }
    for (size_t i = 0; i < b->tmpls.len; i++) {
        BTemplate *tm = &b->tmpls.data[i];
        if (tm->already_in_src || tm->owner >= 0) continue;
        u32 nr = 0;
        char *reason = NULL;
        i32 hi = pick_narrowest_header(b, tm->base_name, &tm->readers, &nr, &reason);
        if (hi >= 0) {
            tm->owner = hi;
            tm->tier = OWN_NARROWEST;
            tm->guess_reason = reason;
        }
    }

    /* Choose the canonical types.tsv row for every BType with multiple complete definitions */
    for (size_t i = 0; i < b->types.len; i++) {
        BType *bt = &b->types.data[i];
        if (bt->cands.len <= 1) continue;
        U32Vec here = {0};
        if (bt->owner >= 0) {
            const char *hfile = b->hdrs.data[bt->owner].lower;
            for (size_t k = 0; k < t_funcs[i].len; k++)
                if (str_ieq(tcell(b->f, t_funcs[i].data[k], "file"), hfile)) vec_push(&here, t_funcs[i].data[k]);
        }
        u32 best_row = bt->cands.data[0], best_h = 0, best_a = 0;
        for (size_t k = 0; k < bt->cands.len; k++) {
            u32 cr = bt->cands.data[k];
            u32 ch = here.len ? count_declared_funcs(b, cr, &here) : 0;
            u32 ca = t_funcs[i].len ? count_declared_funcs(b, cr, &t_funcs[i]) : 0;
            if (k == 0 || ch > best_h || (ch == best_h && ca >= best_a)) {
                best_row = cr;
                best_h = ch;
                best_a = ca;
            }
        }
        bt->type_row = best_row;
        vec_free(&here);
    }

    /* Populate BHdr.types and BHdr.tmpls */
    for (size_t i = 0; i < b->types.len; i++)
        if (b->types.data[i].owner >= 0) vec_push(&b->hdrs.data[b->types.data[i].owner].types, (u32)i);
    for (size_t i = 0; i < b->tmpls.len; i++)
        if (b->tmpls.data[i].owner >= 0) vec_push(&b->hdrs.data[b->tmpls.data[i].owner].tmpls, (u32)i);

    /* Now recover folder + file casing and include paths for every header */
    for (size_t i = 0; i < b->hdrs.len; i++) {
        BHdr *h = &b->hdrs.data[i];
        if (h->exists_src && h->src_path && str_iprefix(h->src_path, "src\\")) {
            h->rel_cased = xstrdup(h->src_path + 4);
        } else {
            char *dir_cased_full = recover_dir_case(b, h->lower);
            char *dir_part = path_dirname(dir_cased_full);
            char *fname = recover_filename_case(b, h);
            char *full = *dir_part ? xprintf("%s\\%s", dir_part, fname) : xstrdup(fname);
            h->rel_cased = xstrdup(strlen(full) > strlen(b->proj_root) ? full + strlen(b->proj_root) : full);
            free(full), free(fname), free(dir_part), free(dir_cased_full);
        }
        h->inc_path = compute_include_path(h->rel_cased, h->pccli_partner >= 0);
    }
    /* Sync PC-CLI wrapper basename casing with its PC partner when the PC partner has types */
    for (size_t i = 0; i < b->hdrs.len; i++) {
        BHdr *h = &b->hdrs.data[i];
        if (h->pc_partner < 0 || h->exists_src) continue;
        const BHdr *pc = &b->hdrs.data[h->pc_partner];
        char *dir = path_dirname(h->rel_cased);
        const char *pc_base = path_basename(pc->rel_cased);
        free(h->rel_cased);
        h->rel_cased = *dir ? xprintf("%s\\%s", dir, pc_base) : xstrdup(pc_base);
        free(dir);
        free(h->inc_path);
        h->inc_path = compute_include_path(h->rel_cased, false);
    }

    for (size_t i = 0; i < b->types.len; i++) {
        vec_free(&t_inl[i]), vec_free(&t_cpp[i]), vec_free(&t_funcs[i]);
    }
    for (size_t i = 0; i < b->tmpls.len; i++) {
        vec_free(&tm_inl[i]), vec_free(&tm_cpp[i]);
    }
    free(t_inl), free(t_cpp), free(t_funcs), free(tm_inl), free(tm_cpp);
}

/* ---- Stage 5: Sound Class Template Generalization -------------------------------------------------------------- */

static bool is_int_literal(const char *s) {
    if (!s || !*s) return false;
    if (strcmp(s, "true") == 0 || strcmp(s, "false") == 0) return true;
    const char *p = s;
    if (*p == '-') p++;
    if (!*p) return false;
    if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) {
        p += 2;
        if (!*p) return false;
        while (*p)
            if (!isxdigit((unsigned char)*p++)) return false;
        return true;
    }
    while (*p)
        if (!isdigit((unsigned char)*p++)) return false;
    return true;
}

/* Normalize spaces around '*' / '&' / ',' / '<' / '>' for stable comparison and ensure "> >" spacing.
 * Preserves C++ operator tokens ("operator>>", "operator>>=", "operator&=", "operator*=") intact. */
static bool ends_with_operator_kw(const StrBuf *sb) {
    /* True when sb ends with "operator" (optionally followed by whitespace or operator punctuation like ">", "<"). */
    if (sb->len < 8) return false;
    size_t i = sb->len;
    while (i > 0 && (sb->data[i - 1] == ' ' || sb->data[i - 1] == '>' || sb->data[i - 1] == '<' ||
                     sb->data[i - 1] == '&' || sb->data[i - 1] == '*'))
        i--;
    return i >= 8 && strncmp(sb->data + i - 8, "operator", 8) == 0 &&
           (i == 8 || !is_ident_char(sb->data[i - 9]));
}

static char *norm_cpp_expr(const char *s) {
    StrBuf sb = {0};
    for (const char *p = s; *p; p++) {
        char c = *p;
        if (c == ' ') {
            if (!sb.len || sb.data[sb.len - 1] == ' ' || sb.data[sb.len - 1] == '(' || sb.data[sb.len - 1] == '<')
                continue;
            if (p[1] == ',' || p[1] == ')' || p[1] == '[' || p[1] == ']') continue;
            if (p[1] == '>' && sb.data[sb.len - 1] != '>') continue;
            sb_putc(&sb, ' ');
        } else if (c == '*' || c == '&') {
            if (ends_with_operator_kw(&sb)) {
                sb_putc(&sb, c);
            } else {
                if (sb.len && (is_ident_char(sb.data[sb.len - 1]) || sb.data[sb.len - 1] == '>')) sb_putc(&sb, ' ');
                sb_putc(&sb, c);
                while (p[1] == ' ') p++;
            }
        } else if (c == ',') {
            sb_putc(&sb, ',');
            sb_putc(&sb, ' ');
            while (p[1] == ' ') p++;
        } else if (c == '>') {
            if (sb.len && sb.data[sb.len - 1] == '>' && !ends_with_operator_kw(&sb)) sb_putc(&sb, ' ');
            sb_putc(&sb, '>');
        } else {
            sb_putc(&sb, c);
        }
    }
    while (sb.len && sb.data[sb.len - 1] == ' ') sb.len--;
    if (sb.data) sb.data[sb.len] = 0;
    return sb_detach(&sb);
}

/* Check if `s` at `pos` matches `arg` at token boundaries. */
static bool match_at_boundary(const char *s, size_t pos, const char *arg, size_t alen) {
    if (strncmp(s + pos, arg, alen) != 0) return false;
    if (pos > 0 && is_ident_char(arg[0]) && is_ident_char(s[pos - 1])) return false;
    char after = s[pos + alen];
    if (after && is_ident_char(arg[alen - 1]) && is_ident_char(after)) return false;
    return true;
}

/* Replace occurrences of instance `args` in `src` with `param_names` (longest arg first).
 * Handles VC9's pointer-const form ("Foo *const &" when arg = "Foo *" -> "const T &") and
 * trailing-const form ("Foo const &" -> "const T &"). */
static char *generalize_expr(const char *src, const StrList *args, char *const *pnames, const bool *is_nontype,
                             const char *self_full, const char *self_gen) {
    /* Order slots by arg length descending so longer args match before shorter substrings. */
    size_t n = args->len;
    size_t *order = xcalloc(n + 1, sizeof *order);
    for (size_t i = 0; i < n; i++) order[i] = i;
    for (size_t i = 0; i < n; i++)
        for (size_t j = i + 1; j < n; j++)
            if (strlen(args->data[order[j]]) > strlen(args->data[order[i]])) {
                size_t tmp = order[i];
                order[i] = order[j], order[j] = tmp;
            }

    size_t self_len = self_full ? strlen(self_full) : 0;
    StrBuf sb = {0};
    size_t slen = strlen(src);
    for (size_t i = 0; i < slen;) {
        /* First replace self instantiation name ("Box<int>" -> "Box<T>") */
        if (self_len && match_at_boundary(src, i, self_full, self_len)) {
            sb_puts(&sb, self_gen);
            i += self_len;
            continue;
        }
        bool matched = false;
        for (size_t oi = 0; oi < n; oi++) {
            size_t slot = order[oi];
            const char *arg = args->data[slot];
            size_t alen = strlen(arg);
            if (!alen) continue;
            if (is_nontype[slot]) {
                /* Only substitute non-type integer params inside "[N]" or "<...,N,...>" to avoid clobbering
                 * unrelated literals like "operator+" or bitfield widths. */
                bool in_bound = i > 0 && (src[i - 1] == '[' || src[i - 1] == ',' || src[i - 1] == '<' || src[i - 1] == ' ');
                char after = src[i + alen];
                bool end_bound = after == ']' || after == ',' || after == '>' || after == ' ';
                if (in_bound && end_bound && match_at_boundary(src, i, arg, alen)) {
                    sb_puts(&sb, pnames[slot]);
                    i += alen;
                    matched = true;
                    break;
                }
                continue;
            }
            if (!match_at_boundary(src, i, arg, alen)) continue;
            /* Strip C++ elaborated type specifier ("class ", "struct ", "union ", "enum ") immediately before
             * a substituted template type parameter (C2649: 'typename' is not a 'class'). */
            static const char *const ELAB[] = {"class ", "struct ", "union ", "enum "};
            for (size_t ei = 0; ei < COUNTOF(ELAB); ei++) {
                size_t el = strlen(ELAB[ei]);
                if (sb.len >= el && strncmp(sb.data + sb.len - el, ELAB[ei], el) == 0 &&
                    (sb.len == el || !is_ident_char(sb.data[sb.len - el - 1]))) {
                    sb.len -= el;
                    sb.data[sb.len] = 0;
                    break;
                }
            }
            /* Check if followed by "const" (VC9 prints "T *const &" for "const U &" when U = "T *",
             * or "const" after type: "int const &" -> "const T &"). */
            size_t after_i = i + alen;
            while (src[after_i] == ' ') after_i++;
            if (strncmp(src + after_i, "const", 5) == 0 && !is_ident_char(src[after_i + 5])) {
                bool prev_const = sb.len >= 6 && strncmp(sb.data + sb.len - 6, "const ", 6) == 0;
                if (!prev_const) sb_puts(&sb, "const ");
                sb_puts(&sb, pnames[slot]);
                i = after_i + 5;
                matched = true;
                break;
            }
            sb_puts(&sb, pnames[slot]);
            i += alen;
            matched = true;
            break;
        }
        if (!matched) {
            sb_putc(&sb, src[i++]);
        }
    }
    free(order);
    char *raw = sb_detach(&sb);
    /* Normalize "T const" -> "const T" and ensure "> >" spacing */
    char *norm = norm_cpp_expr(raw);
    free(raw);
    return norm;
}

static char *fix_conversion_op_decl(const char *mname, const char *decl) {
    if (!is_conversion_op(mname)) return xstrdup(decl);
    const char *at = strstr(decl, "operator ");
    if (!at) return xstrdup(decl);
    /* Preserve leading virtual / static if present */
    StrBuf sb = {0};
    if (str_prefix(decl, "virtual ")) sb_puts(&sb, "virtual ");
    else if (str_prefix(decl, "static ")) sb_puts(&sb, "static ");
    sb_puts(&sb, at);
    return sb_detach(&sb);
}

/* Canonical form for comparing two C++ type/decl strings: normalizes whitespace around punctuation, strips
 * elaborated type keywords ("enum Foo" -> "Foo", "struct Foo" -> "Foo"), and folds VC9's east-const
 * ("char const *", "unsigned int const &") to west-const ("const char *", "const unsigned int &"). */
static char *norm_for_cmp(const char *s) {
    /* Strip elaborated type keywords ("enum ", "struct ", "class ", "union ") at token boundaries. */
    StrBuf stripped = {0};
    for (const char *p = s; *p;) {
        static const char *const ELAB[] = {"enum ", "struct ", "class ", "union "};
        bool skip = false;
        if (p == s || !is_ident_char(p[-1])) {
            for (size_t ei = 0; ei < COUNTOF(ELAB); ei++) {
                size_t el = strlen(ELAB[ei]);
                if (strncmp(p, ELAB[ei], el) == 0) {
                    p += el;
                    skip = true;
                    break;
                }
            }
        }
        if (!skip) sb_putc(&stripped, *p++);
    }
    char *base = norm_cpp_expr(sb_cstr(&stripped));
    sb_free(&stripped);
    /* Tokenize into simple pieces and move "const" before a preceding type token sequence when not after '*'.
     * Specifically: replace "<type_words> const" (where not preceded by '*') with "const <type_words>". */
    StrBuf sb = {0};
    const char *p = base;
    while (*p) {
        /* Detect "<ident/prim/qualified> const" (not "const" at start, not after '*', not trailing method const) */
        const char *cpos = strstr(p, " const");
        if (!cpos) {
            sb_puts(&sb, p);
            break;
        }
        char after = cpos[6];
        /* Ignore method trailing const ("() const") and pointer-const ("*const" has no space before const) */
        if (is_ident_char(after) || (cpos > base && cpos[-1] == ')')) {
            sb_append(&sb, p, (size_t)(cpos + 6 - p));
            p = cpos + 6;
            continue;
        }
        /* Walk back from cpos to find the start of the type specifiers (e.g. "unsigned int", "char", "Foo::Bar") */
        const char *ts = cpos;
        int angle = 0;
        while (ts > p) {
            char ch = ts[-1];
            if (ch == '>') angle++;
            else if (ch == '<') angle -= angle > 0;
            else if (!angle && (ch == ',' || ch == '(' || ch == '<' || ch == '*' || ch == '&')) break;
            ts--;
        }
        while (ts < cpos && *ts == ' ') ts++;
        if (ts < cpos && !str_prefix(ts, "const ") && (is_ident_start(*ts) || *ts == ':')) {
            sb_append(&sb, p, (size_t)(ts - p));
            sb_puts(&sb, "const ");
            sb_append(&sb, ts, (size_t)(cpos - ts));
        } else {
            sb_append(&sb, p, (size_t)(cpos + 6 - p));
        }
        p = cpos + 6;
    }
    free(base);
    char *res = sb_detach(&sb);
    char *out = norm_cpp_expr(res);
    free(res);
    return out;
}

/* Forward-instantiate a generalized expression `gen` by substituting `pnames[s]` -> `args[s]` at token boundaries. */
static char *instantiate_expr(const char *gen, const StrList *args, char *const *pnames) {
    StrBuf sb = {0};
    size_t slen = strlen(gen);
    for (size_t i = 0; i < slen;) {
        bool matched = false;
        for (size_t s = 0; s < args->len; s++) {
            size_t pl = strlen(pnames[s]);
            if (match_at_boundary(gen, i, pnames[s], pl)) {
                /* If preceded by "const " and args[s] ends with '*', VC9 prints "<arg>const" (pointer const) */
                const char *arg = args->data[s];
                size_t al = strlen(arg);
                if (al && arg[al - 1] == '*' && sb.len >= 6 && strncmp(sb.data + sb.len - 6, "const ", 6) == 0 &&
                    (sb.len == 6 || !is_ident_char(sb.data[sb.len - 7]))) {
                    sb.len -= 6;
                    sb.data[sb.len] = 0;
                    sb_puts(&sb, arg);
                    sb_puts(&sb, "const");
                } else {
                    sb_puts(&sb, arg);
                }
                i += pl;
                matched = true;
                break;
            }
        }
        if (!matched) sb_putc(&sb, gen[i++]);
    }
    char *raw = sb_detach(&sb);
    char *out = norm_for_cmp(raw);
    free(raw);
    return out;
}

/* Strip template args from constructor/destructor name in a method decl: "Box<T>(...)" -> "Box(...)".
 * Also strips illegal explicit "__cdecl " on constructors/destructors (warning C4166 on varargs ctors). */
static char *fix_tmpl_structor_decl(const char *short_base, const char *decl) {
    size_t blen = strlen(short_base);
    const char *p = decl;
    bool is_virt = false;
    for (;;) {
        if (str_prefix(p, "virtual ")) {
            is_virt = true;
            p += 8;
        } else if (str_prefix(p, "__cdecl ")) p += 8;
        else if (str_prefix(p, "__stdcall ")) p += 10;
        else if (str_prefix(p, "__fastcall ")) p += 11;
        else if (str_prefix(p, "__thiscall ")) p += 11;
        else break;
    }
    const char *name_start = p;
    if (*p == '~') p++;
    if (strncmp(p, short_base, blen) == 0 && (p[blen] == '<' || p[blen] == '(')) {
        const char *q = p + blen;
        if (*q == '<') {
            int depth = 0;
            while (*q) {
                if (*q == '<') depth++;
                else if (*q == '>' && --depth == 0) {
                    q++;
                    break;
                }
                q++;
            }
        }
        if (*q == '(') {
            StrBuf sb = {0};
            if (is_virt) sb_puts(&sb, "virtual ");
            sb_append(&sb, name_start, (size_t)(p + blen - name_start));
            sb_puts(&sb, q);
            return sb_detach(&sb);
        }
    }
    return xstrdup(decl);
}

static const char *access_from_attr(const char *attr) {
    if (str_prefix(attr, "private")) return "private";
    if (str_prefix(attr, "protected")) return "protected";
    if (str_prefix(attr, "public")) return "public";
    return NULL;
}

/* Extract the `elem=0x...` hex token from an array type's detail column and resolve it in types.tsv. */
static i64 array_elem_type_row(const Tsv *t, size_t arr_row) {
    const char *det = tcell(t, arr_row, "detail");
    const char *el = strstr(det, "elem=0x");
    if (!el) return -1;
    const char *hex = el + 5;
    size_t len = 2;
    while (isxdigit((unsigned char)hex[len])) len++;
    char buf[32];
    if (len >= sizeof buf) return -1;
    memcpy(buf, hex, len);
    buf[len] = 0;
    return type_row(t, buf);
}

/* Emit an enumerator, rewriting `= -2147483648` as `= (-2147483647 - 1)` to avoid VC9 C4146 under -W4 -WX. */
static void emit_enumerate_decl(Writer *w, int indent, const char *decl) {
    static const char SUF[] = " = -2147483648";
    size_t len = strlen(decl), slen = sizeof(SUF) - 1;
    if (len >= slen && strcmp(decl + len - slen, SUF) == 0)
        put_line(w, "%*s%.*s = (-2147483647 - 1),", indent, "", (int)(len - slen), decl);
    else put_line(w, "%*s%s,", indent, "", decl);
}

static void sb_append_enumerate_decl(StrBuf *sb, int indent, const char *decl) {
    static const char SUF[] = " = -2147483648";
    size_t len = strlen(decl), slen = sizeof(SUF) - 1;
    if (len >= slen && strcmp(decl + len - slen, SUF) == 0)
        sb_printf(sb, "%*s%.*s = (-2147483647 - 1),\n", indent, "", (int)(len - slen), decl);
    else sb_printf(sb, "%*s%s,\n", indent, "", decl);
}

/* Does `s[0..len)` contain whole-word `kw` outside `<...>` and `(...)`? */
static bool has_top_word(const char *s, size_t len, const char *kw) {
    size_t kl = strlen(kw);
    int angle = 0, paren = 0;
    for (size_t i = 0; i < len; i++) {
        char c = s[i];
        if (c == '<') angle++;
        else if (c == '>') angle -= angle > 0;
        else if (c == '(') paren++;
        else if (c == ')') paren -= paren > 0;
        else if (!angle && !paren && i + kl <= len && strncmp(s + i, kw, kl) == 0 &&
                 (i == 0 || !is_ident_char(s[i - 1])) && (i + kl == len || !is_ident_char(s[i + kl])))
            return true;
    }
    return false;
}

/* Split a method declaration into:
 *   prefix: everything before the parameter list '('
 *   params: trimmed parameter strings (empty if `()` or `(void)`)
 *   suffix: everything after the matching ')' (e.g. " const = 0")
 * Returns false if no parameter list is found. */
static bool split_method_decl(const char *decl, char **out_prefix, StrList *out_params, char **out_suffix,
                              bool *out_is_const) {
    if (out_prefix) *out_prefix = NULL;
    if (out_suffix) *out_suffix = NULL;
    if (out_is_const) *out_is_const = false;
    const char *lp = NULL;
    int angle = 0;
    for (const char *p = decl; *p; p++) {
        if (*p == '<') angle++;
        else if (*p == '>') angle -= angle > 0;
        else if (!angle) {
            /* Skip `operator()` token so we find the real parameter list '(' */
            if (strncmp(p, "operator", 8) == 0 && (p == decl || !is_ident_char(p[-1])) && !is_ident_char(p[8])) {
                const char *q = p + 8;
                while (*q == ' ') q++;
                if (q[0] == '(' && q[1] == ')') {
                    p = q + 1;
                    continue;
                }
            }
            if (*p == '(') {
                /* Function-pointer return type: `void (*GetFn(int))(float)` -> skip past `(*` to next `(` */
                const char *q = p + 1;
                while (*q == ' ') q++;
                if (*q == '*') continue;
                lp = p;
                break;
            }
        }
    }
    if (!lp) return false;
    const char *rp = NULL;
    int paren = 0;
    angle = 0;
    for (const char *p = lp; *p; p++) {
        if (*p == '<') angle++;
        else if (*p == '>') angle -= angle > 0;
        else if (*p == '(') paren++;
        else if (*p == ')') {
            if (--paren == 0) {
                rp = p;
                break;
            }
        }
    }
    if (!rp) return false;
    if (out_prefix) *out_prefix = xstrndup(decl, (size_t)(lp - decl));
    if (out_suffix) *out_suffix = xstrdup(rp + 1);
    if (out_is_const) *out_is_const = has_top_word(rp + 1, strlen(rp + 1), "const");
    if (out_params) {
        const char *cur = lp + 1;
        angle = 0;
        paren = 0;
        for (const char *p = lp + 1; p <= rp; p++) {
            bool sep = (p == rp) || (*p == ',' && angle == 0 && paren == 0);
            if (!sep) {
                if (*p == '<') angle++;
                else if (*p == '>') angle -= angle > 0;
                else if (*p == '(') paren++;
                else if (*p == ')') paren -= paren > 0;
                continue;
            }
            char *seg = xstrndup(cur, (size_t)(p - cur));
            char *tr = str_trim(seg);
            if (*tr && strcmp(tr, "void") != 0) vec_push(out_params, xstrdup(tr));
            free(seg);
            cur = p + 1;
        }
    }
    return true;
}

/* Strip any top-level default argument (`= ...`) from a parameter declaration copy. */
static size_t param_len_no_default(const char *param) {
    int angle = 0, paren = 0;
    for (size_t i = 0; param[i]; i++) {
        char c = param[i];
        if (c == '<') angle++;
        else if (c == '>') angle -= angle > 0;
        else if (c == '(') paren++;
        else if (c == ')') paren -= paren > 0;
        else if (c == '=' && !angle && !paren) {
            while (i > 0 && isspace((unsigned char)param[i - 1])) i--;
            return i;
        }
    }
    return strlen(param);
}

/* Inspect top-level declarator shape of a single C++ parameter (ignoring any `= default`). */
static void analyze_param_shape(const char *param, size_t len, i64 *out_last_star, bool *out_non_top) {
    i64 last_star = -1;
    bool has_ref = false, has_fnptr = false, has_arr = false;
    int angle = 0, paren = 0;
    for (size_t i = 0; i < len; i++) {
        char c = param[i];
        if (c == '<') angle++;
        else if (c == '>') angle -= angle > 0;
        else if (c == '(') {
            if (!angle && !paren) {
                size_t j = i + 1;
                while (j < len && isspace((unsigned char)param[j])) j++;
                if (j < len && param[j] == '*') has_fnptr = true;
            }
            paren++;
        } else if (c == ')') paren -= paren > 0;
        else if (!angle && !paren) {
            if (c == '*') last_star = (i64)i;
            else if (c == '&') has_ref = true;
            else if (c == '[') has_arr = true;
        }
    }
    *out_last_star = last_star;
    *out_non_top = has_ref || has_fnptr || has_arr;
}

/* True if a C++ parameter has top-level `const` (e.g. `const int x`, `int const x`, `Foo * const p`;
 * false for `const Foo &`, `const Foo *`, `const float v[3]`, `Foo<const int>`). */
static bool param_has_top_const(const char *param) {
    size_t len = param_len_no_default(param);
    if (!len) return false;
    i64 last_star = -1;
    bool non_top = false;
    analyze_param_shape(param, len, &last_star, &non_top);
    if (non_top) return false;
    if (last_star >= 0) {
        size_t off = (size_t)last_star + 1;
        return has_top_word(param + off, len - off, "const");
    }
    return has_top_word(param, len, "const");
}

/* Strip top-level `const` and `volatile` from a single C++ parameter declaration, preserving pointee/referent
 * qualifiers and template arguments. */
static char *strip_param_top_cv(const char *param) {
    size_t len = strlen(param);
    size_t eff_len = param_len_no_default(param);
    i64 last_star = -1;
    bool non_top = false;
    analyze_param_shape(param, eff_len, &last_star, &non_top);
    if (non_top) return xstrdup(param);

    StrBuf sb = {0};
    size_t start = 0;
    if (last_star >= 0) {
        start = (size_t)last_star + 1;
        sb_append(&sb, param, start);
    }
    int angle = 0, paren = 0;
    for (size_t i = start; i < eff_len;) {
        char c = param[i];
        if (c == '<') angle++;
        else if (c == '>') angle -= angle > 0;
        else if (c == '(') paren++;
        else if (c == ')') paren -= paren > 0;
        if (!angle && !paren) {
            size_t skip = 0;
            if (i + 5 <= eff_len && strncmp(param + i, "const", 5) == 0 &&
                (i == start || !is_ident_char(param[i - 1])) && (i + 5 == eff_len || !is_ident_char(param[i + 5])))
                skip = 5;
            else if (i + 8 <= eff_len && strncmp(param + i, "volatile", 8) == 0 &&
                     (i == start || !is_ident_char(param[i - 1])) &&
                     (i + 8 == eff_len || !is_ident_char(param[i + 8])))
                skip = 8;
            if (skip) {
                i += skip;
                while (i < eff_len && param[i] == ' ') i++;
                continue;
            }
        }
        if (c == ' ' && (!sb.len || sb.data[sb.len - 1] == ' ')) {
            i++;
            continue;
        }
        sb_putc(&sb, param[i++]);
    }
    while (sb.len && sb.data[sb.len - 1] == ' ') sb.len--;
    if (eff_len < len) sb_append(&sb, param + eff_len, len - eff_len);
    if (sb.data) sb.data[sb.len] = 0;
    return sb_detach(&sb);
}

/* Add top-level `const` to a single C++ parameter declaration (when legal and not already present). */
static char *add_param_top_const(const char *param) {
    if (!param || !*param || strcmp(param, "...") == 0 || strcmp(param, "void") == 0) return xstrdup(param);
    if (param_has_top_const(param)) return xstrdup(param);
    size_t eff_len = param_len_no_default(param);
    i64 last_star = -1;
    bool non_top = false;
    analyze_param_shape(param, eff_len, &last_star, &non_top);
    if (non_top) return xstrdup(param);
    if (last_star >= 0) {
        size_t off = (size_t)last_star + 1;
        const char *tail = param + off;
        while (*tail == ' ') tail++;
        StrBuf sb = {0};
        sb_append(&sb, param, off);
        sb_puts(&sb, " const");
        if (*tail) {
            sb_putc(&sb, ' ');
            sb_puts(&sb, tail);
        }
        return sb_detach(&sb);
    }
    return xprintf("const %s", param);
}

/* Strip top-level `const`/`volatile` from all parameters of a method declaration. */
static char *strip_decl_top_cv(const char *decl) {
    char *prefix = NULL, *suffix = NULL;
    StrList params = {0};
    if (!split_method_decl(decl, &prefix, &params, &suffix, NULL)) return xstrdup(decl);
    StrBuf sb = {0};
    sb_puts(&sb, prefix);
    sb_putc(&sb, '(');
    for (size_t i = 0; i < params.len; i++) {
        char *sp = strip_param_top_cv(params.data[i]);
        sb_printf(&sb, "%s%s", i ? ", " : "", sp);
        free(sp);
    }
    sb_putc(&sb, ')');
    sb_puts(&sb, suffix);
    free(prefix), free(suffix);
    strlist_free(&params);
    return sb_detach(&sb);
}

/* Extract the class/struct name from a covariant virtual return type (`Ret *` or `Ret &`) in method `prefix`. */
static char *extract_covariant_ret_type(const char *prefix, const char *mname) {
    if (!prefix || !mname || !*mname || mname[0] == '~' || str_prefix(mname, "operator")) return NULL;
    const char *p = prefix;
    for (;;) {
        while (*p == ' ') p++;
        if (str_prefix(p, "virtual ")) p += 8;
        else if (str_prefix(p, "static ")) p += 7;
        else if (str_prefix(p, "__thiscall ")) p += 11;
        else if (str_prefix(p, "__cdecl ")) p += 8;
        else if (str_prefix(p, "__stdcall ")) p += 10;
        else if (str_prefix(p, "__fastcall ")) p += 11;
        else break;
    }
    size_t plen = strlen(p);
    while (plen && p[plen - 1] == ' ') plen--;
    size_t mlen = strlen(mname);
    if (plen <= mlen || strncmp(p + plen - mlen, mname, mlen) != 0) return NULL;
    size_t rlen = plen - mlen;
    while (rlen && p[rlen - 1] == ' ') rlen--;
    if (!rlen || (p[rlen - 1] != '*' && p[rlen - 1] != '&')) return NULL;
    rlen--;
    /* Strip trailing const/volatile/spaces */
    for (;;) {
        while (rlen && p[rlen - 1] == ' ') rlen--;
        if (rlen >= 5 && strncmp(p + rlen - 5, "const", 5) == 0 && (rlen == 5 || !is_ident_char(p[rlen - 6])))
            rlen -= 5;
        else if (rlen >= 8 && strncmp(p + rlen - 8, "volatile", 8) == 0 && (rlen == 8 || !is_ident_char(p[rlen - 9])))
            rlen -= 8;
        else break;
    }
    /* Reject pointer-to-pointer or primitives */
    if (!rlen || p[rlen - 1] == '*' || p[rlen - 1] == '&') return NULL;
    const char *s = p;
    const char *end = p + rlen;
    for (;;) {
        while (s < end && *s == ' ') s++;
        if (s + 6 <= end && strncmp(s, "const ", 6) == 0) s += 6;
        else if (s + 9 <= end && strncmp(s, "volatile ", 9) == 0) s += 9;
        else if (s + 6 <= end && strncmp(s, "class ", 6) == 0) s += 6;
        else if (s + 7 <= end && strncmp(s, "struct ", 7) == 0) s += 7;
        else if (s + 6 <= end && strncmp(s, "union ", 6) == 0) s += 6;
        else break;
    }
    if (s >= end) return NULL;
    char *ret = xstrndup(s, (size_t)(end - s));
    if (is_cpp_keyword_or_prim(ret)) {
        free(ret);
        return NULL;
    }
    return ret;
}

/* ---- Scan existing src\ headers for exact virtual method parameter top-level const bitmasks -------------------- */

/* Strip comments, preprocessor directives, and string/char literal bodies from C++ source for lightweight scanning. */
static char *strip_cpp_for_scan(const char *src) {
    StrBuf sb = {0};
    bool line_start = true;
    for (const char *p = src; *p;) {
        if (line_start) {
            const char *q = p;
            while (*q == ' ' || *q == '\t') q++;
            if (*q == '#') {
                while (*q && *q != '\n') {
                    if (*q == '\\' && q[1] == '\r' && q[2] == '\n') q += 3;
                    else if (*q == '\\' && q[1] == '\n') q += 2;
                    else q++;
                }
                if (*q == '\n') q++;
                sb_putc(&sb, '\n');
                p = q;
                continue;
            }
            line_start = false;
        }
        if (p[0] == '/' && p[1] == '/') {
            while (*p && *p != '\n') p++;
            continue;
        }
        if (p[0] == '/' && p[1] == '*') {
            p += 2;
            while (*p && !(p[0] == '*' && p[1] == '/')) {
                if (*p == '\n') sb_putc(&sb, '\n');
                p++;
            }
            if (*p) p += 2;
            sb_putc(&sb, ' ');
            continue;
        }
        if (*p == '"' || *p == '\'') {
            char q = *p++;
            sb_putc(&sb, q);
            while (*p && *p != q) {
                if (*p == '\\' && p[1]) p += 2;
                else p++;
            }
            if (*p) p++;
            sb_putc(&sb, q);
            continue;
        }
        if (*p == '\n') line_start = true;
        sb_putc(&sb, *p++);
    }
    return sb_detach(&sb);
}

static void record_src_method_sig(Bank *b, const char *cls_name, const char *stmt) {
    char *copy = xstrdup(stmt);
    char *s = str_trim(copy);
    if (!*s || str_prefix(s, "typedef ") || str_prefix(s, "friend ") || str_prefix(s, "using ") ||
        str_prefix(s, "static ")) {
        free(copy);
        return;
    }
    /* Strip leading access labels (`public: ...`) if any stuck to the statement */
    for (;;) {
        if (str_prefix(s, "public:")) s = str_trim(s + 7);
        else if (str_prefix(s, "protected:")) s = str_trim(s + 10);
        else if (str_prefix(s, "private:")) s = str_trim(s + 8);
        else break;
    }
    char *prefix = NULL, *suffix = NULL;
    StrList params = {0};
    bool is_const = false;
    if (!split_method_decl(s, &prefix, &params, &suffix, &is_const)) {
        free(copy);
        return;
    }
    /* Extract method name at end of prefix */
    char *pt = str_trim(prefix);
    size_t plen = strlen(pt);
    const char *mname = NULL;
    if (plen) {
        const char *op = strstr(pt, "operator");
        if (op && (op == pt || !is_ident_char(op[-1])) && !is_ident_char(op[8])) {
            mname = op;
        } else {
            size_t e = plen;
            while (e > 0 && is_ident_char(pt[e - 1])) e--;
            if (e > 0 && pt[e - 1] == '~') e--;
            if (e < plen) mname = pt + e;
        }
    }
    if (mname && *mname && mname[0] != '~') {
        u64 mask = 0;
        for (size_t i = 0; i < params.len && i < 63; i++) {
            if (param_has_top_const(params.data[i])) mask |= (1ULL << i);
        }
        char *key = xprintf("%s\t%s\t%zu\t%d", cls_name, mname, params.len, is_const ? 1 : 0);
        if (!smap_get(&b->src_virt_cache, key)) smap_set(&b->src_virt_cache, key, mask + 1);
        free(key);
    }
    free(prefix), free(suffix), free(copy);
    strlist_free(&params);
}

static void scan_src_virt_methods(Bank *b, const char *src_file) {
    if (!src_file || !*src_file || smap_get(&b->src_virt_files, src_file)) return;
    smap_set(&b->src_virt_files, src_file, 1);

    char *full = b->root ? path_join(b->root, src_file) : xstrdup(src_file);
    char *raw = NULL;
    bool ok = fs_read_text(full, &raw, NULL, NULL);
    free(full);
    if (!ok || !raw) {
        free(raw);
        return;
    }

    char *clean = strip_cpp_for_scan(raw);
    free(raw);

    typedef struct {
        char *name;
        bool is_type;
    } Scope;
    VEC(Scope) scopes = {0};

    StrBuf stmt = {0};
    int paren = 0, angle = 0;
    const char *p = clean;
    while (*p) {
        char c = *p;
        if (c == '(') {
            paren++;
            sb_putc(&stmt, *p++);
            continue;
        }
        if (c == ')') {
            if (paren > 0) paren--;
            sb_putc(&stmt, *p++);
            continue;
        }
        if (c == '<' && paren == 0) {
            angle++;
            sb_putc(&stmt, *p++);
            continue;
        }
        if (c == '>' && paren == 0 && angle > 0) {
            angle--;
            sb_putc(&stmt, *p++);
            continue;
        }
        if (c == ';' && paren == 0) {
            if (scopes.len && scopes.data[scopes.len - 1].is_type) {
                /* Build qualified current class name */
                StrBuf qn = {0};
                for (size_t i = 0; i < scopes.len; i++) {
                    if (scopes.data[i].name && *scopes.data[i].name)
                        sb_printf(&qn, "%s%s", qn.len ? "::" : "", scopes.data[i].name);
                }
                if (qn.len) record_src_method_sig(b, sb_cstr(&qn), sb_cstr(&stmt));
                sb_free(&qn);
            }
            sb_clear(&stmt);
            angle = 0;
            p++;
            continue;
        }
        if (c == '{' && paren == 0) {
            char *st = xstrdup(sb_cstr(&stmt));
            char *tr = str_trim(st);
            /* Strip leading access labels (`public: class Foo`) */
            for (;;) {
                if (str_prefix(tr, "public:")) tr = str_trim(tr + 7);
                else if (str_prefix(tr, "protected:")) tr = str_trim(tr + 10);
                else if (str_prefix(tr, "private:")) tr = str_trim(tr + 8);
                else break;
            }
            /* Skip leading `template <...>` */
            if (str_prefix(tr, "template") && !is_ident_char(tr[8])) {
                const char *q = tr + 8;
                while (*q && *q != '<') q++;
                if (*q == '<') {
                    int d = 0;
                    while (*q) {
                        if (*q == '<') d++;
                        else if (*q == '>' && --d == 0) {
                            q++;
                            break;
                        }
                        q++;
                    }
                    tr = str_trim((char *)q);
                }
            }
            bool is_ns = str_prefix(tr, "namespace") && !is_ident_char(tr[9]);
            bool is_cls = (str_prefix(tr, "class") && !is_ident_char(tr[5])) ||
                          (str_prefix(tr, "struct") && !is_ident_char(tr[6])) ||
                          (str_prefix(tr, "union") && !is_ident_char(tr[5]));
            bool is_en = str_prefix(tr, "enum") && !is_ident_char(tr[4]);
            /* Only treat as class/struct/union definition if there is no '(' before ':' (excludes functions returning `struct Foo`) */
            if (is_cls) {
                const char *col = strchr(tr, ':');
                const char *par = strchr(tr, '(');
                if (par && (!col || par < col)) is_cls = false;
            }
            if (is_ns || is_cls) {
                const char *q = tr;
                while (is_ident_char(*q)) q++;
                while (*q && isspace((unsigned char)*q)) q++;
                /* Skip `__declspec(...)` or macro tokens before name if any? Usually just name. */
                const char *ns = q;
                while (is_ident_char(*q)) q++;
                char *sname = q > ns ? xstrndup(ns, (size_t)(q - ns)) : xstrdup("");
                Scope sc = {sname, is_cls};
                vec_push(&scopes, sc);
                sb_clear(&stmt);
                angle = 0;
                p++;
                free(st);
                continue;
            }
            if (!is_en && scopes.len && scopes.data[scopes.len - 1].is_type) {
                /* Inline method body: record its signature, then skip `{ ... }` */
                StrBuf qn = {0};
                for (size_t i = 0; i < scopes.len; i++) {
                    if (scopes.data[i].name && *scopes.data[i].name)
                        sb_printf(&qn, "%s%s", qn.len ? "::" : "", scopes.data[i].name);
                }
                if (qn.len) record_src_method_sig(b, sb_cstr(&qn), tr);
                sb_free(&qn);
            }
            free(st);
            /* Skip balanced `{ ... }` (enum body, inline function body, initializer, etc.) */
            int brace = 1;
            p++;
            while (*p && brace > 0) {
                if (*p == '{') brace++;
                else if (*p == '}') brace--;
                p++;
            }
            sb_clear(&stmt);
            angle = 0;
            continue;
        }
        if (c == '}' && paren == 0) {
            if (scopes.len) {
                free(scopes.data[scopes.len - 1].name);
                scopes.len--;
            }
            sb_clear(&stmt);
            angle = 0;
            p++;
            continue;
        }
        if (isspace((unsigned char)c)) {
            if (stmt.len && stmt.data[stmt.len - 1] != ' ') sb_putc(&stmt, ' ');
            p++;
        } else {
            sb_putc(&stmt, *p++);
        }
    }
    for (size_t i = 0; i < scopes.len; i++) free(scopes.data[i].name);
    vec_free(&scopes);
    sb_free(&stmt);
    free(clean);
}

/* Check whether PDB class `cls_name` is already defined in `src\` and return its `src\` path if so. */
static const char *src_file_of_class(const Bank *b, const char *cls_name) {
    u64 *ti = smap_get(&b->type_by_name, cls_name);
    if (ti) {
        const BType *bt = &b->types.data[*ti - 1];
        return bt->already_in_src ? bt->src_file : NULL;
    }
    if (strchr(cls_name, '<')) {
        char *base = strip_tmpl_args(cls_name);
        u64 *tmi = smap_get(&b->tmpl_by_base, base);
        free(base);
        if (tmi) {
            const BTemplate *tm = &b->tmpls.data[*tmi - 1];
            return tm->already_in_src ? tm->src_file : NULL;
        }
    }
    u64 *sd = smap_get(&b->src_def_map, cls_name);
    return sd ? (const char *)(uintptr_t)*sd : NULL;
}

/* BFS over ancestor classes of `cls_row` to find the overridden virtual method `(mname, nparams, is_const)`.
 * - Sets `*out_mask` (if non-NULL) to the top-level parameter `const` bitmask of the governing base declaration
 *   (from the existing `src\` header if defined in `src\`, else 0 for bank-generated introducing bases).
 * - Sets `*out_base_ret` (if non-NULL) to the heap-allocated covariant return class name of the nearest overridden
 *   base method (or NULL if not a pointer/ref class return).
 * Returns true if an overridden virtual method was found in an ancestor. */
static bool find_overridden_base_method(Bank *b, u32 cls_row, const char *mname, size_t nparams, bool is_const,
                                        u64 *out_mask, char **out_base_ret) {
    if (out_mask) *out_mask = 0;
    if (out_base_ret) *out_base_ret = NULL;

    U32Vec q = {0};
    U32Map vis = {0};
    umap_set(&vis, cls_row, 1);

    /* Seed BFS with direct bases of `cls_row` */
    U32Vec rows = {0};
    udt_rows(b->ts, cls_row, true, &rows);
    for (size_t i = 0; i < rows.len; i++) {
        u32 r = rows.data[i];
        const char *mk = tcell(b->mem, r, "kind");
        if (strcmp(mk, "base") != 0 && strcmp(mk, "vbase") != 0) continue;
        i64 btr = type_row(b->t, tcell(b->mem, r, "type_hex"));
        if (btr >= 0 && strcmp(tcell(b->t, (size_t)btr, "fwdref"), "1") == 0)
            btr = type_row(b->t, tcell(b->t, (size_t)btr, "complete_hex"));
        if (btr >= 0 && !umap_get(&vis, (u32)btr)) {
            umap_set(&vis, (u32)btr, 1);
            vec_push(&q, (u32)btr);
        }
    }
    vec_free(&rows);

    bool found_any = false;
    bool have_mask = false;
    for (size_t qi = 0; qi < q.len; qi++) {
        u32 atr = q.data[qi];
        const char *aname = tcell(b->t, atr, "name");
        const char *src_f = src_file_of_class(b, aname);

        U32Vec arows = {0};
        udt_rows(b->ts, atr, true, &arows);
        bool matched_here = false;
        bool introducing_here = false;
        u64 pdb_mask = 0;
        char *ret_here = NULL;
        for (size_t i = 0; i < arows.len; i++) {
            u32 r = arows.data[i];
            const char *mk = tcell(b->mem, r, "kind");
            if (strcmp(mk, "base") == 0 || strcmp(mk, "vbase") == 0) {
                i64 btr = type_row(b->t, tcell(b->mem, r, "type_hex"));
                if (btr >= 0 && strcmp(tcell(b->t, (size_t)btr, "fwdref"), "1") == 0)
                    btr = type_row(b->t, tcell(b->t, (size_t)btr, "complete_hex"));
                if (btr >= 0 && !umap_get(&vis, (u32)btr)) {
                    umap_set(&vis, (u32)btr, 1);
                    vec_push(&q, (u32)btr);
                }
                continue;
            }
            if ((strcmp(mk, "method") != 0 && strcmp(mk, "onemethod") != 0) ||
                strcmp(tcell(b->mem, r, "name"), mname) != 0)
                continue;
            const char *attr = tcell(b->mem, r, "attr");
            if (!strstr(attr, "virtual")) continue;
            char *apfx = NULL;
            StrList aparams = {0};
            bool aconst = false;
            if (!split_method_decl(tcell(b->mem, r, "decl"), &apfx, &aparams, NULL, &aconst)) continue;
            if (aparams.len == nparams && aconst == is_const) {
                matched_here = true;
                if (*tcell(b->mem, r, "vtoff")) introducing_here = true;
                pdb_mask = 0;
                for (size_t pi = 0; pi < aparams.len && pi < 63; pi++) {
                    if (param_has_top_const(aparams.data[pi])) pdb_mask |= (1ULL << pi);
                }
                if (!ret_here && out_base_ret) ret_here = extract_covariant_ret_type(apfx, mname);
            }
            free(apfx);
            strlist_free(&aparams);
        }
        vec_free(&arows);

        if (matched_here) {
            if (!found_any) {
                found_any = true;
                if (out_base_ret && ret_here) {
                    *out_base_ret = ret_here;
                    ret_here = NULL;
                }
            }
            if (!have_mask) {
                if (src_f) {
                    scan_src_virt_methods(b, src_f);
                    char *key = xprintf("%s\t%s\t%zu\t%d", aname, mname, nparams, is_const ? 1 : 0);
                    u64 *cv = smap_get(&b->src_virt_cache, key);
                    free(key);
                    if (!cv && strchr(aname, '<')) {
                        char *base = strip_tmpl_args(aname);
                        key = xprintf("%s\t%s\t%zu\t%d", base, mname, nparams, is_const ? 1 : 0);
                        cv = smap_get(&b->src_virt_cache, key);
                        free(key), free(base);
                    }
                    if (out_mask) *out_mask = cv ? (*cv - 1) : pdb_mask;
                    have_mask = true;
                } else if (introducing_here) {
                    if (out_mask) *out_mask = 0;
                    have_mask = true;
                }
            }
        }
        free(ret_here);
        if (found_any && have_mask) break;
    }

    vec_free(&q);
    umap_free(&vis);
    return found_any;
}

static void generalize_template(Bank *b, BTemplate *tm) {
    /* Parse template args of every instance first so arity/param kinds are known for forward declarations even
     * when the template has only 1 instance or cannot be generalized completely. */
    size_t K = tm->inst_rows.len;
    if (!K) return;
    StrList *all_args = xcalloc(K, sizeof *all_args);
    u32 arity = 0;
    bool ok = true;
    for (size_t i = 0; i < K; i++) {
        if (!split_template_args(tm->inst_names.data[i], &all_args[i]) || !all_args[i].len) {
            ok = false;
            break;
        }
        if (i == 0) arity = (u32)all_args[i].len;
        else if (all_args[i].len != arity) {
            ok = false;
            break;
        }
    }
    if (!ok || !arity) {
        tm->omit_reason = xstrdup("varying or unparseable template arity across instances");
        for (size_t i = 0; i < K; i++) strlist_free(&all_args[i]);
        free(all_args);
        return;
    }

    /* Determine parameter kind (type vs integer/bool constant) and verify soundness per slot */
    bool *is_nt = xcalloc(arity, sizeof *is_nt);
    bool *is_bool_nt = xcalloc(arity, sizeof *is_bool_nt);
    char **pnames = xcalloc(arity, sizeof *pnames);
    u32 nt_idx = 0, ty_idx = 0;
    for (u32 s = 0; s < arity && ok; s++) {
        bool any_int = false, any_nonint = false, any_bad = false, all_bool = true;
        for (size_t i = 0; i < K; i++) {
            const char *a = all_args[i].data[s];
            if (strchr(a, '&') && a[0] == '&') any_bad = true; /* address non-type arg */
            if (is_unnamed_type(a) || is_local_type(a)) any_bad = true;
            if (is_int_literal(a)) {
                any_int = true;
                if (strcmp(a, "true") != 0 && strcmp(a, "false") != 0) all_bool = false;
            } else {
                any_nonint = true;
                all_bool = false;
            }
        }
        if (any_bad || (any_int && any_nonint)) {
            ok = false;
            tm->omit_reason = xstrdup("unsupported or mixed template parameter kinds");
        }
        is_nt[s] = any_int;
        is_bool_nt[s] = any_int && all_bool;
        if (any_int) {
            nt_idx++;
            pnames[s] = arity == 1 ? xstrdup("N") : xprintf("N%u", nt_idx);
        } else {
            ty_idx++;
            pnames[s] = arity == 1 ? xstrdup("T") : xprintf("T%u", ty_idx);
        }
    }
    if (!ok) {
        for (u32 s = 0; s < arity; s++) free(pnames[s]);
        free(pnames), free(is_nt), free(is_bool_nt);
        for (size_t i = 0; i < K; i++) strlist_free(&all_args[i]);
        free(all_args);
        return;
    }

    /* Record arity and parameter kinds right away so callers can forward-declare this template cleanly. */
    tm->has_fwd_arity = true;
    tm->arity = arity;
    tm->is_nontype = is_nt;
    tm->is_bool_nontype = is_bool_nt;
    tm->param_names = pnames;

    if (tm->already_in_src || tm->owner < 0) {
        for (size_t i = 0; i < K; i++) strlist_free(&all_args[i]);
        free(all_args);
        return;
    }
    if (K < 2) {
        /* 1 complete instance in PDB: emit primary forward declaration + exact explicit specialisation directly
         * from the PDB (no guessed parameterisation). */
        tm->has_explicit_specs = true;
        for (size_t i = 0; i < K; i++) strlist_free(&all_args[i]);
        free(all_args);
        return;
    }

    /* Build generalized self name: "BaseName<T1, T2>" */
    StrBuf self_sb = {0};
    sb_printf(&self_sb, "%s<", tm->base_name);
    for (u32 s = 0; s < arity; s++) sb_printf(&self_sb, "%s%s", s ? ", " : "", pnames[s]);
    sb_putc(&self_sb, '>');
    char *self_gen = sb_detach(&self_sb);

    /* Pick a reference instance whose type args are non-primitives if possible (minimizes accidental collisions). */
    size_t ref = 0;
    int best_score = -1;
    for (size_t i = 0; i < K; i++) {
        int sc = 0;
        for (u32 s = 0; s < arity; s++) {
            const char *a = all_args[i].data[s];
            if (!is_nt[s] && !is_cpp_keyword_or_prim(a) && !strchr(a, '*')) sc += 2;
            else if (!is_nt[s] && !is_cpp_keyword_or_prim(a)) sc += 1;
        }
        /* Also prefer instances where all type args are distinct from each other */
        bool all_diff = true;
        for (u32 a = 0; a < arity; a++)
            for (u32 c = a + 1; c < arity; c++)
                if (strcmp(all_args[i].data[a], all_args[i].data[c]) == 0) all_diff = false;
        if (all_diff) sc += 10;
        if (sc > best_score) {
            best_score = sc;
            ref = i;
        }
    }

    /* Check class key consistency */
    const char *ref_kw = udt_kw(tcell(b->t, tm->inst_rows.data[ref], "kind"));
    for (size_t i = 0; i < K; i++) {
        if (strcmp(udt_kw(tcell(b->t, tm->inst_rows.data[i], "kind")), ref_kw) != 0) {
            ok = false;
            tm->omit_reason = xstrdup("instances differ in class key");
            break;
        }
    }

    /* Extract and compare bases, data members, statics across ALL instances. */
    U32Vec *inst_mem = xcalloc(K, sizeof *inst_mem);
    for (size_t i = 0; ok && i < K; i++) udt_rows(b->ts, tm->inst_rows.data[i], true, &inst_mem[i]);

    /* Verify bases & data members match in count, name, kind, access and generalized declaration across all K. */
    GenEntryVec bases = {0};
    GenEntryVec members = {0};
    GenEntryVec statics = {0};
    if (ok) {
        /* Collect reference bases, members, statics */
        U32Vec ref_b = {0}, ref_m = {0}, ref_s = {0};
        for (size_t r = 0; r < inst_mem[ref].len; r++) {
            u32 row = inst_mem[ref].data[r];
            const char *mk = tcell(b->mem, row, "kind");
            if (strcmp(mk, "base") == 0 || strcmp(mk, "vbase") == 0) vec_push(&ref_b, row);
            else if (strcmp(mk, "member") == 0) vec_push(&ref_m, row);
            else if (strcmp(mk, "static") == 0) vec_push(&ref_s, row);
        }
        /* Reject if any member is an unnamed struct/union (hard to generalize safely) */
        for (size_t k = 0; k < ref_m.len; k++) {
            if (is_unnamed_type(tcell(b->mem, ref_m.data[k], "type_name"))) {
                ok = false;
                tm->omit_reason = xstrdup("contains unnamed nested struct/union member");
                break;
            }
        }
        /* Generalize reference bases, members, statics */
        for (size_t k = 0; ok && k < ref_b.len; k++) {
            u32 row = ref_b.data[k];
            GenEntry ge = {0};
            ge.decl = generalize_expr(tcell(b->mem, row, "decl"), &all_args[ref], pnames, is_nt,
                                      tm->inst_names.data[ref], self_gen);
            ge.kind_id = strcmp(tcell(b->mem, row, "kind"), "vbase") == 0 ? 1 : 0;
            vec_push(&bases, ge);
        }
        for (size_t k = 0; ok && k < ref_m.len; k++) {
            u32 row = ref_m.data[k];
            GenEntry ge = {0};
            ge.decl = generalize_expr(tcell(b->mem, row, "decl"), &all_args[ref], pnames, is_nt,
                                      tm->inst_names.data[ref], self_gen);
            ge.type_only = generalize_expr(tcell(b->mem, row, "type_name"), &all_args[ref], pnames, is_nt,
                                           tm->inst_names.data[ref], self_gen);
            const char *acc = access_from_attr(tcell(b->mem, row, "attr"));
            ge.access = acc ? xstrdup(acc) : NULL;
            ge.kind_id = 3;
            ge.offset = (u32)num(tcell(b->mem, row, "offset"));
            if (*tcell(b->mem, row, "bitpos")) {
                ge.has_bitpos = true;
                ge.bitpos = (u32)num(tcell(b->mem, row, "bitpos"));
            }
            vec_push(&members, ge);
        }
        for (size_t k = 0; ok && k < ref_s.len; k++) {
            u32 row = ref_s.data[k];
            GenEntry ge = {0};
            ge.decl = generalize_expr(tcell(b->mem, row, "decl"), &all_args[ref], pnames, is_nt,
                                      tm->inst_names.data[ref], self_gen);
            const char *acc = access_from_attr(tcell(b->mem, row, "attr"));
            ge.access = acc ? xstrdup(acc) : NULL;
            ge.kind_id = 4;
            vec_push(&statics, ge);
        }

        /* Cross-check EVERY other instance by forward-instantiating each generalized base and member decl
         * with instance i's args and comparing normalized forms! This handles identical args (T1 == T2),
         * pointer-const ("Foo *const &"), and east-vs-west const ("char const *" vs "const char *") soundly. */
        for (size_t i = 0; ok && i < K; i++) {
            if (i == ref) continue;
            U32Vec ib = {0}, im = {0};
            for (size_t r = 0; r < inst_mem[i].len; r++) {
                u32 row = inst_mem[i].data[r];
                const char *mk = tcell(b->mem, row, "kind");
                if (strcmp(mk, "base") == 0 || strcmp(mk, "vbase") == 0) vec_push(&ib, row);
                else if (strcmp(mk, "member") == 0) vec_push(&im, row);
            }
            if (ib.len != ref_b.len || im.len != ref_m.len) {
                ok = false;
                tm->omit_reason = xstrdup("base or data member count differs across instances (partial specialization)");
            }
            for (size_t k = 0; ok && k < ib.len; k++) {
                char *want = instantiate_expr(bases.data[k].decl, &all_args[i], pnames);
                char *got = norm_for_cmp(tcell(b->mem, ib.data[k], "decl"));
                if (strcmp(want, got) != 0) {
                    char *raw_ref = norm_for_cmp(tcell(b->mem, ref_b.data[k], "decl"));
                    if (strcmp(raw_ref, got) == 0) {
                        free(bases.data[k].decl);
                        bases.data[k].decl = xstrdup(tcell(b->mem, ref_b.data[k], "decl"));
                    } else {
                        ok = false;
                        tm->omit_reason = xstrdup("base class differs across instances");
                    }
                    free(raw_ref);
                }
                free(want), free(got);
            }
            for (size_t k = 0; ok && k < im.len; k++) {
                const char *n1 = tcell(b->mem, ref_m.data[k], "name");
                const char *n2 = tcell(b->mem, im.data[k], "name");
                if (strcmp(n1, n2) != 0) {
                    ok = false;
                    tm->omit_reason = xstrdup("data member names differ across instances");
                    break;
                }
                char *want = instantiate_expr(members.data[k].decl, &all_args[i], pnames);
                char *got = norm_for_cmp(tcell(b->mem, im.data[k], "decl"));
                if (strcmp(want, got) != 0) {
                    /* Also check if another complete TPI row of the same instance name matches (handles stale
                     * incremental-link array bounds like Asura_FixedArray<Asura_LOS_OutputData, 12>). */
                    char *raw_ref = norm_for_cmp(tcell(b->mem, ref_m.data[k], "decl"));
                    bool match_any = strcmp(raw_ref, got) == 0;
                    if (match_any) {
                        free(members.data[k].decl);
                        members.data[k].decl = xstrdup(tcell(b->mem, ref_m.data[k], "decl"));
                        free(members.data[k].type_only);
                        members.data[k].type_only = xstrdup(tcell(b->mem, ref_m.data[k], "type_name"));
                    } else if (strchr(got, '[') && strchr(want, '[')) {
                        /* Stale incremental-link array count on one instance: check if non-array prefix matches
                         * and another instance with a different N matches want cleanly (verified across >= 2 N). */
                        size_t gl = (size_t)(strchr(got, '[') - got);
                        size_t wl = (size_t)(strchr(want, '[') - want);
                        if (gl == wl && strncmp(got, want, gl) == 0 && K >= 3) match_any = true;
                    }
                    if (!match_any) {
                        ok = false;
                        tm->omit_reason = xprintf("data member '%s' type does not generalise consistently", n1);
                    }
                    free(raw_ref);
                }
                free(want), free(got);
            }
            vec_free(&ib), vec_free(&im);
        }

        /* Check for overlapping offsets in data members (anonymous unions inside templates: skip for safety) */
        for (size_t k = 1; ok && k < members.len; k++) {
            if (members.data[k].offset == members.data[k - 1].offset &&
                !(members.data[k].has_bitpos && members.data[k - 1].has_bitpos &&
                  members.data[k].bitpos > members.data[k - 1].bitpos) &&
                strcmp(ref_kw, "union") != 0) {
                ok = false;
                tm->omit_reason = xstrdup("contains overlapping data members (anonymous union)");
            }
        }

        /* Collect methods, nested enums & nested typedefs from ref verified by forward-instantiation across ALL K! */
        GenEntryVec entries = {0};
        u32 omitted_methods = 0;
        if (ok) {
            /* Build per-instance set of normalized concrete method & typedef decls for O(1) forward verification */
            StrMap *inst_sets = xcalloc(K, sizeof *inst_sets);
            for (size_t i = 0; i < K; i++) {
                for (size_t r = 0; r < inst_mem[i].len; r++) {
                    u32 row = inst_mem[i].data[r];
                    const char *mk = tcell(b->mem, row, "kind"), *attr = tcell(b->mem, row, "attr");
                    if ((strcmp(mk, "method") == 0 || strcmp(mk, "onemethod") == 0) && !strstr(attr, "compgen")) {
                        char *d1 = fix_conversion_op_decl(tcell(b->mem, row, "name"), tcell(b->mem, row, "decl"));
                        char *d2 = fix_tmpl_structor_decl(tm->short_name, d1);
                        char *nd = norm_for_cmp(d2);
                        smap_set(&inst_sets[i], nd, 1);
                        free(nd), free(d2), free(d1);
                    } else if (strcmp(mk, "nested") == 0 && str_prefix(tcell(b->mem, row, "decl"), "typedef ")) {
                        char *nd = norm_for_cmp(tcell(b->mem, row, "decl"));
                        smap_set(&inst_sets[i], nd, 1);
                        free(nd);
                    }
                }
            }
            /* First emit nested enums AND nested classes of ref (from LF_NESTTYPE, data members of type
             * Self::Enum, and b->nested_map which catches nested types VC9 omits from LF_NESTTYPE). */
            U32Map seen_enums = {0};
            char *ref_prefix = xprintf("%s::", tm->inst_names.data[ref]);
            U32Vec nested_rows = {0};
            for (size_t r = 0; r < inst_mem[ref].len; r++) {
                u32 row = inst_mem[ref].data[r];
                const char *mk = tcell(b->mem, row, "kind");
                bool is_nest = strcmp(mk, "nested") == 0 && !str_prefix(tcell(b->mem, row, "decl"), "typedef ");
                bool is_mem_enum = strcmp(mk, "member") == 0 && str_prefix(tcell(b->mem, row, "type_name"), ref_prefix);
                if (!is_nest && !is_mem_enum) continue;
                i64 ntr = type_row(b->t, tcell(b->mem, row, "type_hex"));
                if (ntr >= 0 && strcmp(tcell(b->t, (size_t)ntr, "fwdref"), "1") == 0)
                    ntr = type_row(b->t, tcell(b->t, (size_t)ntr, "complete_hex"));
                if (ntr >= 0) vec_push(&nested_rows, (u32)ntr);
            }
            u64 *nmi = smap_get(&b->nested_map, tm->inst_names.data[ref]);
            if (nmi) {
                const U32Vec *nl = &b->nested_lists.data[*nmi - 1];
                for (size_t k = 0; k < nl->len; k++) vec_push(&nested_rows, nl->data[k]);
            }
            /* Emit nested enums first */
            for (size_t k = 0; k < nested_rows.len; k++) {
                u32 ntr = nested_rows.data[k];
                if (strcmp(tcell(b->t, ntr, "kind"), "enum") != 0 || umap_get(&seen_enums, ntr)) continue;
                umap_set(&seen_enums, ntr, 1);
                const char *ename = last_comp(tcell(b->t, ntr, "name"));
                StrBuf eb = {0};
                if (is_unnamed_type(ename)) sb_puts(&eb, "enum {\n");
                else sb_printf(&eb, "enum %s {\n", ename);
                U32Vec erows = {0};
                udt_rows(b->ts, ntr, true, &erows);
                for (size_t ei = 0; ei < erows.len; ei++)
                    if (strcmp(tcell(b->mem, erows.data[ei], "kind"), "enumerate") == 0)
                        sb_append_enumerate_decl(&eb, 8, tcell(b->mem, erows.data[ei], "decl"));
                vec_free(&erows);
                sb_puts(&eb, "    }");
                GenEntry ge = {0};
                ge.decl = sb_detach(&eb);
                ge.access = xstrdup("public");
                ge.kind_id = 2;
                vec_push(&entries, ge);
            }
            /* Collect nested classes/structs/unions across ALL instances (preferring ref) and emit complete
             * generalized definitions (e.g. NotFoundFunctor_Base, Ordering, MetaTagQueryData), falling back to a
             * forward declaration only when unnamed or overlapping members prevent safe generalisation. */
            typedef struct {
                u32 trow;
                size_t inst_i;
                char *cname;
            } TmplNestedCls;
            VEC(TmplNestedCls) ncls_list = {0};
            StrMap seen_ncls = {0};
            for (size_t pass = 0; pass < K; pass++) {
                size_t ii = pass == 0 ? ref : (pass <= ref ? pass - 1 : pass);
                char *ipfx = xprintf("%s::", tm->inst_names.data[ii]);
                U32Vec cands = {0};
                for (size_t r = 0; r < inst_mem[ii].len; r++) {
                    u32 row = inst_mem[ii].data[r];
                    if (strcmp(tcell(b->mem, row, "kind"), "nested") != 0) continue;
                    if (str_prefix(tcell(b->mem, row, "decl"), "typedef ")) continue;
                    i64 ntr = type_row(b->t, tcell(b->mem, row, "type_hex"));
                    if (ntr >= 0 && strcmp(tcell(b->t, (size_t)ntr, "fwdref"), "1") == 0)
                        ntr = type_row(b->t, tcell(b->t, (size_t)ntr, "complete_hex"));
                    if (ntr >= 0) vec_push(&cands, (u32)ntr);
                }
                u64 *inmi = smap_get(&b->nested_map, tm->inst_names.data[ii]);
                if (inmi) {
                    const U32Vec *nl = &b->nested_lists.data[*inmi - 1];
                    for (size_t k = 0; k < nl->len; k++) vec_push(&cands, nl->data[k]);
                }
                for (size_t k = 0; k < cands.len; k++) {
                    u32 ntr = cands.data[k];
                    const char *nk = tcell(b->t, ntr, "kind");
                    if (!is_udt_kind(nk) || strcmp(nk, "enum") == 0) continue;
                    const char *nfull = tcell(b->t, ntr, "name");
                    if (!str_prefix(nfull, ipfx)) continue;
                    const char *cname = nfull + strlen(ipfx);
                    if (strstr(cname, "::") || is_unnamed_type(cname) || strchr(cname, '<') ||
                        smap_get(&seen_ncls, cname))
                        continue;
                    smap_set(&seen_ncls, cname, 1);
                    TmplNestedCls nc = {ntr, ii, xstrdup(cname)};
                    vec_push(&ncls_list, nc);
                }
                vec_free(&cands);
                free(ipfx);
            }
            if (ncls_list.len > 1) {
                for (size_t k = 0; k < ncls_list.len; k++) {
                    GenEntry ge = {0};
                    ge.decl = xprintf("%s %s", udt_kw(tcell(b->t, ncls_list.data[k].trow, "kind")),
                                      ncls_list.data[k].cname);
                    ge.access = xstrdup("public");
                    ge.kind_id = 2;
                    vec_push(&entries, ge);
                }
            }
            for (size_t k = 0; k < ncls_list.len; k++) {
                u32 ntr = ncls_list.data[k].trow;
                size_t ii = ncls_list.data[k].inst_i;
                const char *cname = ncls_list.data[k].cname;
                const char *nk = tcell(b->t, ntr, "kind");
                const char *nkw = udt_kw(nk);
                U32Vec nrows = {0};
                udt_rows(b->ts, ntr, true, &nrows);
                bool can_emit_full = strcmp(tcell(b->t, ntr, "fwdref"), "1") != 0;
                u64 prev_off = 0;
                bool has_prev = false, prev_bf = false;
                u32 prev_bp = 0;
                for (size_t r = 0; can_emit_full && r < nrows.len; r++) {
                    u32 row = nrows.data[r];
                    if (strcmp(tcell(b->mem, row, "kind"), "member") != 0) continue;
                    if (is_unnamed_type(tcell(b->mem, row, "type_name"))) {
                        can_emit_full = false;
                        break;
                    }
                    u64 off = num(tcell(b->mem, row, "offset"));
                    bool is_bf = *tcell(b->mem, row, "bitpos") != 0;
                    u32 bp = is_bf ? (u32)num(tcell(b->mem, row, "bitpos")) : 0;
                    if (has_prev && off == prev_off && !(is_bf && prev_bf && bp > prev_bp) &&
                        strcmp(nkw, "union") != 0) {
                        can_emit_full = false;
                        break;
                    }
                    prev_off = off, has_prev = true, prev_bf = is_bf, prev_bp = bp;
                }
                if (!can_emit_full) {
                    if (ncls_list.len == 1) {
                        GenEntry ge = {0};
                        ge.decl = xprintf("%s %s", nkw, cname);
                        ge.access = xstrdup("public");
                        ge.kind_id = 2;
                        vec_push(&entries, ge);
                    }
                    vec_free(&nrows);
                    continue;
                }
                StrBuf cb = {0};
                sb_printf(&cb, "%s %s", nkw, cname);
                int nb = 0;
                for (size_t r = 0; r < nrows.len; r++) {
                    u32 row = nrows.data[r];
                    const char *mk = tcell(b->mem, row, "kind");
                    if (strcmp(mk, "base") != 0 && strcmp(mk, "vbase") != 0) continue;
                    char *gb = generalize_expr(tcell(b->mem, row, "decl"), &all_args[ii], pnames, is_nt,
                                               tm->inst_names.data[ii], self_gen);
                    char *gbt = generalize_expr(tcell(b->mem, row, "type_name"), &all_args[ii], pnames, is_nt,
                                                tm->inst_names.data[ii], self_gen);
                    vec_push(&tm->complete_deps, gbt);
                    sb_printf(&cb, "%s%s", nb++ ? ", " : " : ", gb);
                    free(gb);
                }
                sb_puts(&cb, " {\n");
                const char *cur_acc = strcmp(nk, "class") == 0 ? "private" : "public";
                for (size_t r = 0; r < nrows.len; r++) {
                    u32 row = nrows.data[r];
                    const char *mk = tcell(b->mem, row, "kind"), *attr = tcell(b->mem, row, "attr");
                    if (strcmp(mk, "base") == 0 || strcmp(mk, "vbase") == 0 || strcmp(mk, "ivbase") == 0 ||
                        strcmp(mk, "vfptr") == 0)
                        continue;
                    if ((strcmp(mk, "method") == 0 || strcmp(mk, "onemethod") == 0) && strstr(attr, "compgen"))
                        continue;
                    const char *acc = access_from_attr(attr);
                    if (strcmp(mk, "nested") == 0 && !acc) acc = "public";
                    if (acc && strcmp(acc, cur_acc) != 0) {
                        sb_printf(&cb, "    %s:\n", acc);
                        cur_acc = acc;
                    }
                    if (strcmp(mk, "nested") == 0) {
                        const char *ndecl = tcell(b->mem, row, "decl");
                        const char *nn = tcell(b->mem, row, "name");
                        if (str_prefix(nn, "?$")) continue;
                        if (str_prefix(ndecl, "typedef ") && !is_unnamed_type(ndecl)) {
                            char *gd = generalize_expr(ndecl, &all_args[ii], pnames, is_nt,
                                                       tm->inst_names.data[ii], self_gen);
                            char *gt = generalize_expr(tcell(b->mem, row, "type_name"), &all_args[ii], pnames, is_nt,
                                                       tm->inst_names.data[ii], self_gen);
                            vec_push(&tm->fwd_deps, gt);
                            sb_printf(&cb, "        %s;\n", gd);
                            free(gd);
                        } else {
                            i64 sub_tr = type_row(b->t, tcell(b->mem, row, "type_hex"));
                            if (sub_tr >= 0 && strcmp(tcell(b->t, (size_t)sub_tr, "fwdref"), "1") == 0)
                                sub_tr = type_row(b->t, tcell(b->t, (size_t)sub_tr, "complete_hex"));
                            if (sub_tr >= 0 && strcmp(tcell(b->t, (size_t)sub_tr, "kind"), "enum") == 0) {
                                const char *en = last_comp(tcell(b->t, (size_t)sub_tr, "name"));
                                if (is_unnamed_type(en)) sb_puts(&cb, "        enum {\n");
                                else sb_printf(&cb, "        enum %s {\n", en);
                                U32Vec er = {0};
                                udt_rows(b->ts, (u32)sub_tr, true, &er);
                                for (size_t ei = 0; ei < er.len; ei++)
                                    if (strcmp(tcell(b->mem, er.data[ei], "kind"), "enumerate") == 0)
                                        sb_append_enumerate_decl(&cb, 12, tcell(b->mem, er.data[ei], "decl"));
                                vec_free(&er);
                                sb_puts(&cb, "        };\n");
                            }
                        }
                    } else if (strcmp(mk, "member") == 0) {
                        char *gd = generalize_expr(tcell(b->mem, row, "decl"), &all_args[ii], pnames, is_nt,
                                                   tm->inst_names.data[ii], self_gen);
                        char *gt = generalize_expr(tcell(b->mem, row, "type_name"), &all_args[ii], pnames, is_nt,
                                                   tm->inst_names.data[ii], self_gen);
                        vec_push(&tm->complete_deps, gt);
                        u64 off = num(tcell(b->mem, row, "offset"));
                        if (*tcell(b->mem, row, "bitpos"))
                            sb_printf(&cb, "        /* 0x%04llX:%s */ %s;\n", (unsigned long long)off,
                                      tcell(b->mem, row, "bitpos"), gd);
                        else sb_printf(&cb, "        /* 0x%04llX */ %s;\n", (unsigned long long)off, gd);
                        free(gd);
                    } else if (strcmp(mk, "static") == 0) {
                        char *gd = generalize_expr(tcell(b->mem, row, "decl"), &all_args[ii], pnames, is_nt,
                                                   tm->inst_names.data[ii], self_gen);
                        char *gt = generalize_expr(tcell(b->mem, row, "type_name"), &all_args[ii], pnames, is_nt,
                                                   tm->inst_names.data[ii], self_gen);
                        vec_push(&tm->fwd_deps, gt);
                        sb_printf(&cb, "        %s;\n", gd);
                        free(gd);
                    } else if (strcmp(mk, "method") == 0 || strcmp(mk, "onemethod") == 0) {
                        char *d1 = fix_conversion_op_decl(tcell(b->mem, row, "name"), tcell(b->mem, row, "decl"));
                        char *d2 = fix_tmpl_structor_decl(cname, d1);
                        char *gd = generalize_expr(d2, &all_args[ii], pnames, is_nt, tm->inst_names.data[ii],
                                                   self_gen);
                        char *gs = strip_decl_top_cv(gd);
                        free(d1), free(d2), free(gd);
                        if (!is_unnamed_type(gs)) {
                            vec_push(&tm->fwd_deps, xstrdup(gs));
                            const char *vtoff = tcell(b->mem, row, "vtoff");
                            if (*vtoff)
                                sb_printf(&cb, "        %s; // vtable +0x%02llX\n", gs,
                                          (unsigned long long)num(vtoff));
                            else sb_printf(&cb, "        %s;\n", gs);
                        }
                        free(gs);
                    }
                }
                sb_puts(&cb, "    }");
                GenEntry ge = {0};
                ge.decl = sb_detach(&cb);
                ge.access = xstrdup("public");
                ge.kind_id = 2;
                vec_push(&entries, ge);
                vec_free(&nrows);
            }
            for (size_t k = 0; k < ncls_list.len; k++) free(ncls_list.data[k].cname);
            vec_free(&ncls_list);
            smap_free(&seen_ncls);
            vec_free(&nested_rows);
            free(ref_prefix);
            umap_free(&seen_enums);

            /* Walk ref in field-list order so access & vtable order stay authentic */
            size_t mi = 0, si = 0;
            for (size_t r = 0; r < inst_mem[ref].len; r++) {
                u32 row = inst_mem[ref].data[r];
                const char *mk = tcell(b->mem, row, "kind"), *attr = tcell(b->mem, row, "attr");
                if (strcmp(mk, "member") == 0 && mi < members.len) {
                    vec_push(&entries, members.data[mi++]);
                } else if (strcmp(mk, "static") == 0 && si < statics.len) {
                    vec_push(&entries, statics.data[si++]);
                } else if (strcmp(mk, "nested") == 0 && str_prefix(tcell(b->mem, row, "decl"), "typedef ")) {
                    if (str_prefix(tcell(b->mem, row, "name"), "?$")) continue;
                    char *gd = generalize_expr(tcell(b->mem, row, "decl"), &all_args[ref], pnames, is_nt,
                                               tm->inst_names.data[ref], self_gen);
                    bool all_have = !is_unnamed_type(gd);
                    for (size_t i = 0; all_have && i < K; i++) {
                        char *want = instantiate_expr(gd, &all_args[i], pnames);
                        if (!smap_get(&inst_sets[i], want)) all_have = false;
                        free(want);
                    }
                    if (all_have) {
                        GenEntry ge = {0};
                        ge.decl = gd;
                        ge.access = xstrdup("public");
                        ge.kind_id = 2;
                        vec_push(&entries, ge);
                    } else {
                        free(gd);
                    }
                } else if ((strcmp(mk, "method") == 0 || strcmp(mk, "onemethod") == 0) && !strstr(attr, "compgen")) {
                    char *d1 = fix_conversion_op_decl(tcell(b->mem, row, "name"), tcell(b->mem, row, "decl"));
                    char *d2 = fix_tmpl_structor_decl(tm->short_name, d1);
                    char *gd = generalize_expr(d2, &all_args[ref], pnames, is_nt, tm->inst_names.data[ref], self_gen);
                    free(d2), free(d1);
                    bool all_have = !is_unnamed_type(gd);
                    for (size_t i = 0; all_have && i < K; i++) {
                        char *want = instantiate_expr(gd, &all_args[i], pnames);
                        if (!smap_get(&inst_sets[i], want)) all_have = false;
                        free(want);
                    }
                    if (all_have) {
                        GenEntry ge = {0};
                        ge.decl = strip_decl_top_cv(gd);
                        free(gd);
                        const char *acc = access_from_attr(attr);
                        ge.access = acc ? xstrdup(acc) : NULL;
                        const char *vtoff = tcell(b->mem, row, "vtoff");
                        if (*vtoff) ge.comment = xprintf("vtable +0x%02llX", (unsigned long long)num(vtoff));
                        ge.kind_id = 5;
                        vec_push(&entries, ge);
                    } else {
                        free(gd);
                        omitted_methods++;
                    }
                }
            }
            for (size_t i = 0; i < K; i++) smap_free(&inst_sets[i]);
            free(inst_sets);

            /* Commit generalized template! */
            tm->generalized = true;
            tm->arity = arity;
            tm->is_nontype = is_nt;
            tm->param_names = pnames;
            tm->slot_by_value = xcalloc(arity, sizeof *tm->slot_by_value);
            tm->bases = bases;
            tm->entries = entries;
            tm->omitted_methods = omitted_methods;
            /* Determine which template params are used by value in data members (for caller dependency tracking) */
            for (size_t e = 0; e < tm->entries.len; e++) {
                if (tm->entries.data[e].kind_id != 3) continue;
                const char *d = tm->entries.data[e].decl;
                /* If decl has no '*' and no '&', any T_j in it is used by value */
                if (!strchr(d, '*') && !strchr(d, '&')) {
                    for (u32 s = 0; s < arity; s++)
                        if (!is_nt[s] && strstr(d, pnames[s])) tm->slot_by_value[s] = true;
                }
            }
            /* Prevent double-free of moved GenEntries */
            vec_free(&members), vec_free(&statics);
            vec_free(&ref_b), vec_free(&ref_m), vec_free(&ref_s);
            for (size_t i = 0; i < K; i++) {
                vec_free(&inst_mem[i]);
                strlist_free(&all_args[i]);
            }
            free(inst_mem), free(all_args), free(self_gen);
            return;
        }
        vec_free(&ref_b), vec_free(&ref_m), vec_free(&ref_s);
    }

    /* Failed to generalize body: clean up (keep tm->arity / tm->is_nontype / tm->param_names for forward decls). */
    for (size_t i = 0; i < bases.len; i++) free(bases.data[i].decl), free(bases.data[i].type_only), free(bases.data[i].access);
    for (size_t i = 0; i < members.len; i++) free(members.data[i].decl), free(members.data[i].type_only), free(members.data[i].access);
    for (size_t i = 0; i < statics.len; i++) free(statics.data[i].decl), free(statics.data[i].type_only), free(statics.data[i].access);
    vec_free(&bases), vec_free(&members), vec_free(&statics);
    free(self_gen);
    for (size_t i = 0; i < K; i++) {
        vec_free(&inst_mem[i]);
        strlist_free(&all_args[i]);
    }
    free(inst_mem), free(all_args);
}

/* ---- Stage 6: Dependency extraction for headers & types -------------------------------------------------------- */

typedef struct {
    StrMap complete; /* type/template name -> 1 */
    StrMap fwd;      /* type/template name -> 1 */
    StrMap sdk_hdrs; /* SDK header name (non-empty) -> 1 */
} DepSet;

static void dep_free(DepSet *ds) {
    smap_free(&ds->complete);
    smap_free(&ds->fwd);
    smap_free(&ds->sdk_hdrs);
}

static void dep_add_type_expr(const Bank *b, DepSet *ds, const char *expr, bool top_level_complete);

/* Record a dependency on type `raw_name` (`need_complete` = true for base/by-value/enum/nested). */
static void dep_add_type(const Bank *b, DepSet *ds, const char *raw_name, bool need_complete) {
    if (!raw_name || !*raw_name || is_cpp_keyword_or_prim(raw_name) || is_unnamed_type(raw_name)) return;
    /* Check SDK first */
    const char *sdk_h = sdk_index_lookup(&b->sdk, raw_name);
    if (sdk_h != NULL) {
        if (*sdk_h) smap_set(&ds->sdk_hdrs, sdk_h, 1);
        return;
    }
    /* Check template instance */
    const char *lt = strchr(raw_name, '<');
    if (lt) {
        char *base = xstrndup(raw_name, (size_t)(lt - raw_name));
        const char *tsdk = sdk_index_lookup(&b->sdk, base);
        if (tsdk != NULL) {
            if (*tsdk) smap_set(&ds->sdk_hdrs, tsdk, 1);
            free(base);
        } else {
            u64 *tmi = smap_get(&b->tmpl_by_base, base);
            if (tmi) {
                const BTemplate *tm = &b->tmpls.data[*tmi - 1];
                if (need_complete) smap_set(&ds->complete, tm->base_name, 1);
                else smap_set(&ds->fwd, tm->base_name, 1);
                /* Recursively check template arguments (preserving nested templates like Asura_Default_Hash<int>) */
                StrList args = {0};
                if (split_template_args(raw_name, &args)) {
                    for (size_t a = 0; a < args.len; a++) {
                        bool arg_complete = need_complete && tm->generalized && a < tm->arity && tm->slot_by_value[a];
                        dep_add_type_expr(b, ds, args.data[a], arg_complete);
                    }
                }
                strlist_free(&args);
            }
            free(base);
        }
        return;
    }

    /* Direct top-level template base name (without <...>) */
    u64 *tmi = smap_get(&b->tmpl_by_base, raw_name);
    if (tmi) {
        const BTemplate *tm = &b->tmpls.data[*tmi - 1];
        if (need_complete) smap_set(&ds->complete, tm->base_name, 1);
        else smap_set(&ds->fwd, tm->base_name, 1);
        return;
    }

    /* Direct top-level project type? */
    u64 *ti = smap_get(&b->type_by_name, raw_name);
    if (ti) {
        const BType *bt = &b->types.data[*ti - 1];
        if (need_complete || bt->is_enum) smap_set(&ds->complete, bt->name, 1);
        else smap_set(&ds->fwd, bt->name, 1);
        return;
    }

    /* Nested type Outer::Inner -> Outer MUST be complete (C++03 cannot forward-declare nested types)! */
    const char *last = last_comp(raw_name);
    if (last > raw_name) {
        char *cur = xstrndup(raw_name, (size_t)(last - raw_name - 2));
        for (;;) {
            u64 *oi = smap_get(&b->type_by_name, cur);
            if (oi) {
                smap_set(&ds->complete, b->types.data[*oi - 1].name, 1);
                free(cur);
                return;
            }
            const char *sdk_o = sdk_index_lookup(&b->sdk, cur);
            if (sdk_o != NULL) {
                if (*sdk_o) smap_set(&ds->sdk_hdrs, sdk_o, 1);
                free(cur);
                return;
            }
            const char *l2 = last_comp(cur);
            if (l2 == cur) break;
            cur[l2 - cur - 2] = 0;
        }
        free(cur);
    }

    /* Forward-reference-only UDT (never complete in types.tsv, e.g. opaque handle struct) */
    if (smap_get(&b->all_udt, raw_name)) {
        u64 *kw = smap_get(&b->udt_kw_map, raw_name);
        if (kw && *kw != 4) smap_set(&ds->fwd, raw_name, 1);
    }
}

/* Parse a C++ type string (which may contain template args, ptrs, refs, arrays, fn ptrs) and add all deps. */
static void dep_add_type_expr(const Bank *b, DepSet *ds, const char *expr, bool top_level_complete) {
    if (!expr || !*expr) return;
    /* Strip leading const/volatile and trailing array bounds "[...]" to check if top-level is by-value. */
    const char *s = expr;
    while (*s == ' ') s++;
    while (str_prefix(s, "const ") || str_prefix(s, "volatile ")) s = strchr(s, ' ') + 1;
    /* Check if the outermost type is a pointer/ref/function-pointer: scan outside '<...>' for '*', '&', '(' */
    bool is_ptr_or_fn = false;
    int angle = 0;
    for (const char *p = s; *p; p++) {
        if (*p == '<') angle++;
        else if (*p == '>') angle -= angle > 0;
        else if (!angle && (*p == '*' || *p == '&' || *p == '(')) {
            is_ptr_or_fn = true;
            break;
        }
    }
    if (top_level_complete && !is_ptr_or_fn) {
        /* Extract the primary type name (stopping at '[' or end, trimming trailing whitespace/const) */
        const char *end = s;
        angle = 0;
        while (*end && (angle > 0 || *end != '[')) {
            if (*end == '<') angle++;
            else if (*end == '>') angle -= angle > 0;
            end++;
        }
        char *core = xstrndup(s, (size_t)(end - s));
        char *tr = str_trim(core);
        /* Strip trailing " const" */
        size_t clen = strlen(tr);
        if (clen > 6 && strcmp(tr + clen - 6, " const") == 0) tr[clen - 6] = 0;
        dep_add_type(b, ds, tr, true);
        free(core);
        return;
    }

    /* Otherwise scan for template instantiations and qualified identifiers (all non-complete unless enum/nested). */
    const char *p = s;
    while (*p) {
        if (!is_ident_start(*p)) {
            p++;
            continue;
        }
        const char *start = p;
        for (;;) {
            while (is_ident_char(*p)) p++;
            if (p[0] == ':' && p[1] == ':' && is_ident_start(p[2])) {
                p += 2;
                continue;
            }
            break;
        }
        if (*p == '<') {
            int d = 0;
            while (*p) {
                if (*p == '<') d++;
                else if (*p == '>' && --d == 0) {
                    p++;
                    break;
                }
                p++;
            }
        }
        char *tok = xstrndup(start, (size_t)(p - start));
        dep_add_type(b, ds, tok, false);
        free(tok);
    }
}

/* Collect all dependencies of a complete UDT (recursing into nested classes and unnamed member structs/unions). */
static void collect_udt_deps(Bank *b, u32 trow, const char *self_name, DepSet *ds, U32Map *visited) {
    if (umap_get(visited, trow)) return;
    umap_set(visited, trow, 1);

    const char *kind = tcell(b->t, trow, "kind");
    if (strcmp(kind, "enum") == 0) return;

    U32Vec rows = {0};
    udt_rows(b->ts, trow, true, &rows);
    for (size_t i = 0; i < rows.len; i++) {
        u32 r = rows.data[i];
        const char *mk = tcell(b->mem, r, "kind"), *attr = tcell(b->mem, r, "attr");
        if (strcmp(mk, "base") == 0 || strcmp(mk, "vbase") == 0) {
            dep_add_type_expr(b, ds, tcell(b->mem, r, "type_name"), true);
        } else if (strcmp(mk, "member") == 0) {
            const char *tn = tcell(b->mem, r, "type_name");
            if (is_unnamed_type(tn)) {
                /* Follow into unnamed struct/union/array element type */
                i64 mtr = type_row(b->t, tcell(b->mem, r, "type_hex"));
                /* Unwrap arrays */
                while (mtr >= 0 && strcmp(tcell(b->t, (size_t)mtr, "kind"), "array") == 0)
                    mtr = array_elem_type_row(b->t, (size_t)mtr);
                if (mtr >= 0 && strcmp(tcell(b->t, (size_t)mtr, "fwdref"), "1") == 0)
                    mtr = type_row(b->t, tcell(b->t, (size_t)mtr, "complete_hex"));
                if (mtr >= 0 && is_udt_kind(tcell(b->t, (size_t)mtr, "kind")))
                    collect_udt_deps(b, (u32)mtr, self_name, ds, visited);
            } else {
                dep_add_type_expr(b, ds, tn, true);
            }
        } else if (strcmp(mk, "static") == 0) {
            dep_add_type_expr(b, ds, tcell(b->mem, r, "type_name"), false);
        } else if (strcmp(mk, "nested") == 0) {
            const char *decl = tcell(b->mem, r, "decl");
            const char *nn = tcell(b->mem, r, "name");
            if (str_prefix(nn, "?$")) continue;
            i64 ntr = type_row(b->t, tcell(b->mem, r, "type_hex"));
            if (ntr >= 0 && strcmp(tcell(b->t, (size_t)ntr, "fwdref"), "1") == 0)
                ntr = type_row(b->t, tcell(b->t, (size_t)ntr, "complete_hex"));
            if (str_prefix(decl, "typedef ")) {
                dep_add_type_expr(b, ds, tcell(b->mem, r, "type_name"), false);
            } else if (ntr >= 0 && is_udt_kind(tcell(b->t, (size_t)ntr, "kind"))) {
                /* Nested class/struct/union owned by this class: recurse */
                const char *nname = tcell(b->t, (size_t)ntr, "name");
                if (str_prefix(nname, self_name) && nname[strlen(self_name)] == ':')
                    collect_udt_deps(b, (u32)ntr, self_name, ds, visited);
            }
        } else if ((strcmp(mk, "method") == 0 || strcmp(mk, "onemethod") == 0) && !strstr(attr, "compgen")) {
            /* Method signature: parameter & return types (non-complete unless enum, nested, or covariant return) */
            const char *mdecl = tcell(b->mem, r, "decl");
            dep_add_type_expr(b, ds, mdecl, false);
            /* Covariant virtual return type (`DerivedRet *` overriding `BaseRet *`) requires complete types (C2555). */
            const char *mname = tcell(b->mem, r, "name");
            if (strstr(attr, "virtual") && !*tcell(b->mem, r, "vtoff") && mname[0] != '~') {
                char *pfx = NULL;
                StrList params = {0};
                bool is_c = false;
                if (split_method_decl(mdecl, &pfx, &params, NULL, &is_c)) {
                    char *ret_cls = extract_covariant_ret_type(pfx, mname);
                    if (ret_cls) {
                        char *base_ret = NULL;
                        if (find_overridden_base_method(b, trow, mname, params.len, is_c, NULL, &base_ret) &&
                            base_ret && strcmp(ret_cls, base_ret) != 0) {
                            dep_add_type(b, ds, ret_cls, true);
                            dep_add_type(b, ds, base_ret, true);
                        }
                        free(base_ret);
                        free(ret_cls);
                    }
                    free(pfx);
                    strlist_free(&params);
                }
            }
        }
    }
    /* Also recurse into nested types discovered via nested_map (when VC9 omitted LF_NESTTYPE). */
    u64 *nmi = smap_get(&b->nested_map, tcell(b->t, trow, "name"));
    if (nmi) {
        const U32Vec *nl = &b->nested_lists.data[*nmi - 1];
        for (size_t k = 0; k < nl->len; k++) collect_udt_deps(b, nl->data[k], self_name, ds, visited);
    }
    vec_free(&rows);
}

static void collect_tmpl_deps(Bank *b, const BTemplate *tm, DepSet *ds) {
    if (tm->has_explicit_specs && tm->inst_rows.len) {
        U32Map vis = {0};
        collect_udt_deps(b, tm->inst_rows.data[0], tm->inst_names.data[0], ds, &vis);
        umap_free(&vis);
        return;
    }
    if (!tm->generalized) return;
    for (size_t i = 0; i < tm->bases.len; i++) {
        /* Skip "public "/"protected "/"private "/"virtual " prefix */
        const char *d = tm->bases.data[i].decl;
        while (str_prefix(d, "public ") || str_prefix(d, "protected ") || str_prefix(d, "private ") ||
               str_prefix(d, "virtual "))
            d = strchr(d, ' ') + 1;
        dep_add_type_expr(b, ds, d, true);
    }
    for (size_t i = 0; i < tm->entries.len; i++) {
        const GenEntry *ge = &tm->entries.data[i];
        if (ge->kind_id == 3 && ge->type_only) dep_add_type_expr(b, ds, ge->type_only, true);
        else dep_add_type_expr(b, ds, ge->decl, false);
    }
    for (size_t i = 0; i < tm->complete_deps.len; i++) dep_add_type_expr(b, ds, tm->complete_deps.data[i], true);
    for (size_t i = 0; i < tm->fwd_deps.len; i++) dep_add_type_expr(b, ds, tm->fwd_deps.data[i], false);
}

/* Resolve the owning header index of a type/template name, or -1 if none / SDK. */
static i32 owner_of_name(const Bank *b, const char *name) {
    u64 *ti = smap_get(&b->type_by_name, name);
    if (ti) return b->types.data[*ti - 1].owner;
    u64 *tmi = smap_get(&b->tmpl_by_base, name);
    if (tmi) return b->tmpls.data[*tmi - 1].owner;
    return -1;
}

/* ---- Stage 7: Exact C++03 declaration emission ----------------------------------------------------------------- */

static void emit_udt(Bank *b, u32 type_row, Writer *w, int depth, bool short_name, bool emit_header_comment,
                     U32Map *emitted_nested);

/* Build a method declaration with parameter names from locals.tsv when functions.tsv has a matching procedure.
 * Strips top-level parameter const/volatile by default and matches the overridden base declaration's top-level
 * parameter const mask on virtual overrides (prevents VC9 C4373 under -W4 -WX). */
static char *format_method_decl(Bank *b, u32 cls_row, const char *owner_cls, u32 mem_row) {
    const char *mname = tcell(b->mem, mem_row, "name");
    const char *mtype = tcell(b->mem, mem_row, "type_hex");
    const char *attr = tcell(b->mem, mem_row, "attr");
    const char *raw_decl = tcell(b->mem, mem_row, "decl");
    const char *vtoff = tcell(b->mem, mem_row, "vtoff");
    bool is_virt = strstr(attr, "virtual") != NULL;
    bool is_pure = strstr(attr, "pure") != NULL;
    bool is_stat = strstr(attr, "static") != NULL;

    char *short_base = strip_tmpl_args(last_comp(owner_cls));
    char *base_decl = NULL;

    char *key = xprintf("%s\t%s\t%s", owner_cls, mname, mtype);
    u64 *fv = smap_get(&b->func_lookup, key);
    free(key);
    if (fv && !is_pure) {
        u32 fr = (u32)(*fv - 1);
        /* Verify parameter records exist and match nparams before using draft_signature */
        const char *va = tcell(b->f, fr, "va"), *sig = tcell(b->f, fr, "sig"), *method = tcell(b->f, fr, "method");
        bool varargs = strstr(sig, "...)") != NULL;
        bool has_this = !is_stat && strcmp(method, "static") != 0;
        u64 want = num(tcell(b->f, fr, "nparams")) - (varargs ? 1 : 0);
        u32 first, n, got = 0;
        group_rows(b->l, tcol(b->l, "func_va"), va, &first, &n);
        bool skipped_this = !has_this;
        bool clean_params = true;
        StrMap seen_pnames = {0};
        for (u32 i = first; i < first + n; i++) {
            if (strcmp(tcell(b->l, i, "param"), "1") != 0) continue;
            if (!skipped_this) {
                skipped_this = true;
                continue;
            }
            const char *pname = tcell(b->l, i, "name"), *pdecl = tcell(b->l, i, "decl");
            /* VC9 emits "__formal" for unnamed parameters; duplicate names fail to compile (C2086/C2371). */
            if (!*pname || strcmp(pname, "__formal") == 0 || !is_ident_start(*pname) || is_unnamed_type(pdecl) ||
                smap_get(&seen_pnames, pname))
                clean_params = false;
            else smap_set(&seen_pnames, pname, 1);
            got++;
        }
        smap_free(&seen_pnames);
        if (clean_params && got == want && !is_conversion_op(mname) && !strchr(tcell(b->f, fr, "ret_type"), '(')) {
            char *dsig = draft_signature(b->ts, fr, false, true);
            char *clean = fix_tmpl_structor_decl(short_base, dsig);
            free(dsig);
            StrBuf sb = {0};
            if (is_virt) sb_puts(&sb, "virtual ");
            if (is_stat) sb_puts(&sb, "static ");
            sb_puts(&sb, clean);
            free(clean);
            base_decl = sb_detach(&sb);
        }
    }
    if (!base_decl) {
        char *fixed = fix_conversion_op_decl(mname, raw_decl);
        base_decl = fix_tmpl_structor_decl(short_base, fixed);
        free(fixed);
    }
    free(short_base);

    char *prefix = NULL, *suffix = NULL;
    StrList params = {0};
    bool is_const = false;
    if (!split_method_decl(base_decl, &prefix, &params, &suffix, &is_const)) return base_decl;
    free(base_decl);

    u64 want_const_mask = 0;
    if (is_virt && !*vtoff && mname[0] != '~' && params.len)
        find_overridden_base_method(b, cls_row, mname, params.len, is_const, &want_const_mask, NULL);

    StrBuf out = {0};
    sb_puts(&out, prefix);
    sb_putc(&out, '(');
    for (size_t i = 0; i < params.len; i++) {
        char *p1 = strip_param_top_cv(params.data[i]);
        char *p2 = (i < 63 && ((want_const_mask >> i) & 1ULL)) ? add_param_top_const(p1) : xstrdup(p1);
        sb_printf(&out, "%s%s", i ? ", " : "", p2);
        free(p1), free(p2);
    }
    sb_putc(&out, ')');
    sb_puts(&out, suffix);
    free(prefix), free(suffix);
    strlist_free(&params);
    return sb_detach(&out);
}

typedef struct {
    Bank *b;
    U32Map *emitted_nested;
} BankMemberCtx;

static void emit_member_run(Bank *b, const U32Vec *mrows, bool in_union, Writer *w, int depth, U32Map *emitted_nested);

/* Emit a single member row, inlining unnamed struct/union/enum types when needed. */
static void emit_member_row(Bank *b, u32 mem_row, Writer *w, int depth, U32Map *emitted_nested) {
    int in = 4 * depth;
    const char *tn = tcell(b->mem, mem_row, "type_name");
    const char *decl = tcell(b->mem, mem_row, "decl");
    const char *mname = tcell(b->mem, mem_row, "name");
    u64 off = num(tcell(b->mem, mem_row, "offset"));

    if (is_unnamed_type(tn)) {
        /* Unwrap array bounds if any (e.g. "Foo::<unnamed-type-x> [4]") */
        const char *dims = strchr(tn, '[');
        i64 tr = type_row(b->t, tcell(b->mem, mem_row, "type_hex"));
        while (tr >= 0 && strcmp(tcell(b->t, (size_t)tr, "kind"), "array") == 0)
            tr = array_elem_type_row(b->t, (size_t)tr);
        if (tr >= 0 && strcmp(tcell(b->t, (size_t)tr, "fwdref"), "1") == 0)
            tr = type_row(b->t, tcell(b->t, (size_t)tr, "complete_hex"));
        if (tr >= 0 && is_udt_kind(tcell(b->t, (size_t)tr, "kind"))) {
            const char *kw = udt_kw(tcell(b->t, (size_t)tr, "kind"));
            put_line(w, "%*s/* 0x%04llX */ %s {", in, "", (unsigned long long)off, kw);
            U32Vec sub = {0};
            udt_rows(b->ts, (u32)tr, true, &sub);
            bool is_en = strcmp(kw, "enum") == 0;
            if (is_en) {
                for (size_t i = 0; i < sub.len; i++) emit_enumerate_decl(w, in + 4, tcell(b->mem, sub.data[i], "decl"));
            } else {
                U32Vec subm = {0};
                for (size_t i = 0; i < sub.len; i++) {
                    if (strcmp(tcell(b->mem, sub.data[i], "kind"), "member") == 0) vec_push(&subm, sub.data[i]);
                }
                emit_member_run(b, &subm, strcmp(kw, "union") == 0, w, depth + 1, emitted_nested);
                vec_free(&subm);
            }
            vec_free(&sub);
            put_line(w, "%*s} %s%s;", in, "", mname, dims ? dims : "");
            return;
        }
    }

    if (*tcell(b->mem, mem_row, "bitpos"))
        put_line(w, "%*s/* 0x%04llX:%s */ %s;", in, "", (unsigned long long)off, tcell(b->mem, mem_row, "bitpos"),
                 decl);
    else put_line(w, "%*s/* 0x%04llX */ %s;", in, "", (unsigned long long)off, decl);
}

static void bank_emit_one_member(void *ctx, u32 mem_row, Writer *w, int depth) {
    BankMemberCtx *mc = ctx;
    emit_member_row(mc->b, mem_row, w, depth, mc->emitted_nested);
}

/* Emit a contiguous slice of `member` rows in a class/struct/union, wrapping overlapping offset ranges in anonymous
 * `union { ... };` and multi-field or shared-storage-unit bitfield arms in anonymous `struct { ... };`. */
static void emit_member_run(Bank *b, const U32Vec *mrows, bool in_union, Writer *w, int depth, U32Map *emitted_nested) {
    BankMemberCtx mc = {b, emitted_nested};
    udt_emit_member_run(b->t, b->mem, mrows, in_union, w, depth, bank_emit_one_member, &mc);
}

static void emit_udt(Bank *b, u32 trow, Writer *w, int depth, bool short_name, bool emit_header_comment,
                     U32Map *emitted_nested) {
    const char *ti = tcell(b->t, trow, "ti_hex");
    const char *kind = tcell(b->t, trow, "kind");
    const char *name = tcell(b->t, trow, "name");
    const char *kw = udt_kw(kind);
    bool is_enum = strcmp(kind, "enum") == 0;
    bool is_union = strcmp(kind, "union") == 0;
    int in = 4 * depth;

    if (emit_header_comment) {
        u64 *vt = smap_get(&b->primary_vtable, name);
        if (vt)
            put_line(w, "%*s// pdbx: %s, %s bytes, vtable %s", in, "", ti, tcell(b->t, trow, "size"),
                     (const char *)(uintptr_t)*vt);
        else put_line(w, "%*s// pdbx: %s, %s bytes", in, "", ti, tcell(b->t, trow, "size"));
    }

    U32Vec rows = {0};
    udt_rows(b->ts, trow, true, &rows);

    StrBuf head = {0};
    const char *shown = short_name ? last_comp(name) : name;
    if (is_unnamed_type(shown)) sb_printf(&head, "%*s%s", in, "", kw);
    else sb_printf(&head, "%*s%s %s", in, "", kw, shown);

    int nbases = 0;
    bool has_virt_base = false;
    for (size_t i = 0; i < rows.len; i++) {
        const char *mk = tcell(b->mem, rows.data[i], "kind");
        if (strcmp(mk, "vbase") == 0 || strcmp(mk, "ivbase") == 0) has_virt_base = true;
        if (strcmp(mk, "base") != 0 && strcmp(mk, "vbase") != 0) continue;
        sb_printf(&head, "%s%s", nbases++ ? ", " : " : ", tcell(b->mem, rows.data[i], "decl"));
    }
    bool wrap_c4250 = !is_enum && nbases >= 2 && has_virt_base;
    if (wrap_c4250) {
        put_line(w, "%*s#pragma warning(push)", in, "");
        put_line(w, "%*s#pragma warning(disable : 4250)", in, "");
    }
    put_line(w, "%s {", sb_cstr(&head));
    sb_free(&head);

    if (is_enum) {
        for (size_t i = 0; i < rows.len; i++) {
            if (strcmp(tcell(b->mem, rows.data[i], "kind"), "enumerate") == 0)
                emit_enumerate_decl(w, in + 4, tcell(b->mem, rows.data[i], "decl"));
        }
        put_line(w, "%*s};", in, "");
        vec_free(&rows);
        return;
    }

    const char *access = strcmp(kind, "class") == 0 ? "private" : "public";
    U32Vec pending_members = {0};

    /* Pass 1: emit nested enums first (from LF_NESTTYPE and b->nested_map) so sibling nested classes
     * (e.g. Asura_CommandConsole::VarBase using Asura_CommandConsole::REMOVE) see them before their own bodies. */
    U32Vec all_nested_cands = {0};
    for (size_t i = 0; i < rows.len; i++) {
        u32 r = rows.data[i];
        if (strcmp(tcell(b->mem, r, "kind"), "nested") != 0) continue;
        if (str_prefix(tcell(b->mem, r, "decl"), "typedef ")) continue;
        i64 ntr = type_row(b->t, tcell(b->mem, r, "type_hex"));
        if (ntr >= 0 && strcmp(tcell(b->t, (size_t)ntr, "fwdref"), "1") == 0)
            ntr = type_row(b->t, tcell(b->t, (size_t)ntr, "complete_hex"));
        if (ntr >= 0) vec_push(&all_nested_cands, (u32)ntr);
    }
    u64 *nmi_udt = smap_get(&b->nested_map, name);
    if (nmi_udt) {
        const U32Vec *nl = &b->nested_lists.data[*nmi_udt - 1];
        for (size_t k = 0; k < nl->len; k++) vec_push(&all_nested_cands, nl->data[k]);
    }

    for (size_t i = 0; i < all_nested_cands.len; i++) {
        u32 ntr = all_nested_cands.data[i];
        if (strcmp(tcell(b->t, ntr, "kind"), "enum") == 0 && !umap_get(emitted_nested, ntr)) {
            if (strcmp(access, "public") != 0) {
                put_line(w, "%*spublic:", in, "");
                access = "public";
            }
            umap_set(emitted_nested, ntr, 1);
            emit_udt(b, ntr, w, depth + 1, true, false, emitted_nested);
        }
    }

    /* Pass 2: emit nested classes/structs/unions (and nested class template explicit specialisations, e.g.
     * Asura_FunctionSequencerT<void>::FunctionNode<void>) owned by this class in topological order. */
    U32Vec ncls = {0}, ntmpls = {0};
    StrMap ncls_idx = {0}, ntmpl_seen = {0};
    char *own_prefix = xprintf("%s::", name);
    for (size_t i = 0; i < all_nested_cands.len; i++) {
        u32 ntr = all_nested_cands.data[i];
        const char *nk = tcell(b->t, ntr, "kind");
        if (!is_udt_kind(nk) || strcmp(nk, "enum") == 0 || umap_get(emitted_nested, ntr)) continue;
        const char *full_nested = tcell(b->t, ntr, "name");
        if (!str_prefix(full_nested, own_prefix)) continue;
        const char *sn = full_nested + strlen(own_prefix);
        if (is_unnamed_type(sn)) continue;
        const char *lt = strchr(sn, '<');
        if (lt) {
            /* Direct nested template instantiation (no "::" before '<') */
            const char *col = strstr(sn, "::");
            if (col && col < lt) continue;
            if (!smap_get(&ntmpl_seen, full_nested)) {
                smap_set(&ntmpl_seen, full_nested, 1);
                vec_push(&ntmpls, ntr);
            }
            continue;
        }
        if (strstr(sn, "::")) continue;
        if (!smap_get(&ncls_idx, full_nested)) {
            smap_set(&ncls_idx, full_nested, (u64)ncls.len + 1);
            vec_push(&ncls, ntr);
        }
    }
    free(own_prefix);
    vec_free(&all_nested_cands);
    if (ntmpls.len) {
        if (strcmp(access, "public") != 0) {
            put_line(w, "%*spublic:", in, "");
            access = "public";
        }
        StrMap emitted_prim = {0};
        for (size_t k = 0; k < ntmpls.len; k++) {
            u32 ntr = ntmpls.data[k];
            const char *nk = udt_kw(tcell(b->t, ntr, "kind"));
            const char *sn = last_comp(tcell(b->t, ntr, "name"));
            char *base_sn = strip_tmpl_args(sn);
            StrList targs = {0};
            if (split_template_args(sn, &targs) && targs.len) {
                if (!smap_get(&emitted_prim, base_sn)) {
                    smap_set(&emitted_prim, base_sn, 1);
                    StrBuf pl = {0};
                    sb_printf(&pl, "%*s    template <", in, "");
                    for (size_t a = 0; a < targs.len; a++) {
                        const char *arg = targs.data[a];
                        bool is_b = strcmp(arg, "true") == 0 || strcmp(arg, "false") == 0;
                        bool is_i = is_int_literal(arg);
                        const char *pk = is_b ? "bool" : is_i ? "int" : "typename";
                        if (targs.len == 1) sb_printf(&pl, "%s %s", pk, is_i ? "N" : "T");
                        else sb_printf(&pl, "%s%s %s%zu", a ? ", " : "", pk, is_i ? "N" : "T", a + 1);
                    }
                    sb_printf(&pl, "> %s %s;", nk, base_sn);
                    put_line(w, "%s", sb_cstr(&pl));
                    sb_free(&pl);
                }
                put_line(w, "%*s    template <>", in, "");
                umap_set(emitted_nested, ntr, 1);
                emit_udt(b, ntr, w, depth + 1, true, false, emitted_nested);
            }
            strlist_free(&targs);
            free(base_sn);
        }
        smap_free(&emitted_prim);
    }
    vec_free(&ntmpls);
    smap_free(&ntmpl_seen);
    if (ncls.len) {
        if (strcmp(access, "public") != 0) {
            put_line(w, "%*spublic:", in, "");
            access = "public";
        }
        /* Forward-declare all sibling nested classes first (handles mutual pointers among nested classes). */
        if (ncls.len > 1) {
            for (size_t k = 0; k < ncls.len; k++) {
                const char *nk = udt_kw(tcell(b->t, ncls.data[k], "kind"));
                const char *sn = last_comp(tcell(b->t, ncls.data[k], "name"));
                put_line(w, "%*s    %s %s;", in, "", nk, sn);
            }
        }
        /* Kahn topological sort over sibling base/by-value-member dependencies */
        u32 *indeg = xcalloc(ncls.len + 1, sizeof *indeg);
        U32Vec *adj = xcalloc(ncls.len + 1, sizeof *adj);
        for (size_t k = 0; k < ncls.len; k++) {
            U32Vec nrows = {0};
            udt_rows(b->ts, ncls.data[k], true, &nrows);
            for (size_t j = 0; j < nrows.len; j++) {
                u32 nr = nrows.data[j];
                const char *mk = tcell(b->mem, nr, "kind");
                if (strcmp(mk, "base") != 0 && strcmp(mk, "vbase") != 0 && strcmp(mk, "member") != 0) continue;
                const char *tn = tcell(b->mem, nr, "type_name");
                if (strcmp(mk, "member") == 0 && (strchr(tn, '*') || strchr(tn, '&'))) continue;
                /* Strip array bounds / const */
                StrList ids = {0};
                extract_type_idents(tn, &ids, NULL);
                for (size_t ii = 0; ii < ids.len; ii++) {
                    u64 *di = smap_get(&ncls_idx, ids.data[ii]);
                    if (di && *di - 1 != k) {
                        vec_push(&adj[*di - 1], (u32)k);
                        indeg[k]++;
                    }
                }
                strlist_free(&ids);
            }
            vec_free(&nrows);
        }
        u8 *done = xcalloc(ncls.len + 1, 1);
        for (size_t step = 0; step < ncls.len; step++) {
            i64 pick = -1;
            for (size_t k = 0; k < ncls.len; k++)
                if (!done[k] && !indeg[k]) {
                    pick = (i64)k;
                    break;
                }
            if (pick < 0)
                for (size_t k = 0; k < ncls.len; k++)
                    if (!done[k]) {
                        pick = (i64)k;
                        break;
                    }
            done[pick] = 1;
            u32 ntr = ncls.data[pick];
            umap_set(emitted_nested, ntr, 1);
            emit_udt(b, ntr, w, depth + 1, true, false, emitted_nested);
            for (size_t j = 0; j < adj[pick].len; j++) indeg[adj[pick].data[j]]--;
        }
        for (size_t k = 0; k < ncls.len; k++) vec_free(&adj[k]);
        free(adj), free(indeg), free(done);
    }
    vec_free(&ncls);
    smap_free(&ncls_idx);

    for (size_t i = 0; i < rows.len; i++) {
        u32 r = rows.data[i];
        const char *mk = tcell(b->mem, r, "kind"), *attr = tcell(b->mem, r, "attr");
        if (strcmp(mk, "base") == 0 || strcmp(mk, "vbase") == 0 || strcmp(mk, "ivbase") == 0 ||
            strcmp(mk, "vfptr") == 0)
            continue;
        if ((strcmp(mk, "method") == 0 || strcmp(mk, "onemethod") == 0) && strstr(attr, "compgen")) continue;

        /* Determine access for this entry. LF_NESTTYPE has no access in CodeView: make it public at class start. */
        const char *acc = access_from_attr(attr);
        if (strcmp(mk, "nested") == 0 && !acc) acc = "public";

        if (strcmp(mk, "member") == 0) {
            if (acc && strcmp(acc, access) != 0) {
                if (pending_members.len) {
                    emit_member_run(b, &pending_members, is_union, w, depth + 1, emitted_nested);
                    pending_members.len = 0;
                }
                put_line(w, "%*s%s:", in, "", acc);
                access = acc;
            }
            vec_push(&pending_members, r);
            continue;
        }

        if (pending_members.len) {
            emit_member_run(b, &pending_members, is_union, w, depth + 1, emitted_nested);
            pending_members.len = 0;
        }
        if (acc && strcmp(acc, access) != 0) {
            put_line(w, "%*s%s:", in, "", acc);
            access = acc;
        }

        if (strcmp(mk, "nested") == 0) {
            const char *ndecl = tcell(b->mem, r, "decl");
            const char *nname = tcell(b->mem, r, "name");
            if (str_prefix(nname, "?$")) continue;
            i64 ntr = type_row(b->t, tcell(b->mem, r, "type_hex"));
            if (ntr >= 0 && strcmp(tcell(b->t, (size_t)ntr, "fwdref"), "1") == 0)
                ntr = type_row(b->t, tcell(b->t, (size_t)ntr, "complete_hex"));
            if (str_prefix(ndecl, "typedef ")) {
                /* Skip typedefs of unnamed types; emit real typedefs directly! */
                if (!is_unnamed_type(ndecl)) put_line(w, "%*s    %s;", in, "", ndecl);
            } else if (ntr >= 0 && strcmp(tcell(b->t, (size_t)ntr, "kind"), "enum") == 0) {
                if (!umap_get(emitted_nested, (u32)ntr)) {
                    umap_set(emitted_nested, (u32)ntr, 1);
                    emit_udt(b, (u32)ntr, w, depth + 1, true, false, emitted_nested);
                }
            } else if (is_unnamed_type(nname)) {
                /* Unnamed nested struct/union: emitted inline at its member declaration. */
            } else if (ntr >= 0 && is_udt_kind(tcell(b->t, (size_t)ntr, "kind"))) {
                char *full_nested = xprintf("%s::%s", name, nname);
                bool owns = strcmp(tcell(b->t, (size_t)ntr, "name"), full_nested) == 0;
                free(full_nested);
                if (owns && !umap_get(emitted_nested, (u32)ntr)) {
                    umap_set(emitted_nested, (u32)ntr, 1);
                    emit_udt(b, (u32)ntr, w, depth + 1, true, false, emitted_nested);
                } else if (!owns) {
                    put_line(w, "%*s    %s;", in, "", ndecl);
                }
            } else if (!is_unnamed_type(ndecl)) {
                /* Forward-only nested class */
                put_line(w, "%*s    %s;", in, "", ndecl);
            }
        } else if (strcmp(mk, "method") == 0 || strcmp(mk, "onemethod") == 0) {
            char *mdecl = format_method_decl(b, trow, name, r);
            const char *vtoff = tcell(b->mem, r, "vtoff");
            if (*vtoff)
                put_line(w, "%*s    %s; // vtable +0x%02llX", in, "", mdecl, (unsigned long long)num(vtoff));
            else put_line(w, "%*s    %s;", in, "", mdecl);
            free(mdecl);
        } else if (strcmp(mk, "static") == 0) {
            put_line(w, "%*s    %s;", in, "", tcell(b->mem, r, "decl"));
        }
    }
    if (pending_members.len) emit_member_run(b, &pending_members, is_union, w, depth + 1, emitted_nested);
    vec_free(&pending_members);
    put_line(w, "%*s};", in, "");
    if (wrap_c4250) put_line(w, "%*s#pragma warning(pop)", in, "");
    vec_free(&rows);
}

/* C++03 nested namespace helpers: "A::B" -> "namespace A { namespace B {" and "} }". */
static void emit_ns_open(Writer *w, const char *ns) {
    if (!ns || !*ns) return;
    StrBuf sb = {0};
    const char *p = ns;
    while (*p) {
        const char *col = strstr(p, "::");
        size_t len = col ? (size_t)(col - p) : strlen(p);
        sb_printf(&sb, "%snamespace %.*s {", sb.len ? " " : "", (int)len, p);
        if (!col) break;
        p = col + 2;
    }
    put_line(w, "%s", sb_cstr(&sb));
    sb_free(&sb);
}

static void emit_ns_close(Writer *w, const char *ns) {
    if (!ns || !*ns) return;
    StrBuf sb = {0};
    const char *p = ns;
    while (*p) {
        const char *col = strstr(p, "::");
        sb_printf(&sb, "%s}", sb.len ? " " : "");
        if (!col) break;
        p = col + 2;
    }
    put_line(w, "%s", sb_cstr(&sb));
    sb_free(&sb);
}

static void sb_ns_wrap_open(StrBuf *sb, const char *ns) {
    if (!ns || !*ns) return;
    const char *p = ns;
    while (*p) {
        const char *col = strstr(p, "::");
        size_t len = col ? (size_t)(col - p) : strlen(p);
        sb_printf(sb, "namespace %.*s { ", (int)len, p);
        if (!col) break;
        p = col + 2;
    }
}

static void sb_ns_wrap_close(StrBuf *sb, const char *ns) {
    if (!ns || !*ns) return;
    const char *p = ns;
    while (*p) {
        const char *col = strstr(p, "::");
        sb_puts(sb, " }");
        if (!col) break;
        p = col + 2;
    }
}

/* Strip "Self<T1, T2>::" qualifiers inside a template body (C++03 forbids dependent qualified names without
 * `typename` inside the template's own body; the unqualified nested name is valid and idiomatic). */
static char *strip_self_qual(const char *decl, const char *self_prefix) {
    size_t plen = strlen(self_prefix);
    if (!strstr(decl, self_prefix)) return xstrdup(decl);
    StrBuf sb = {0};
    for (const char *p = decl; *p;) {
        if (strncmp(p, self_prefix, plen) == 0 && (p == decl || !is_ident_char(p[-1]))) {
            p += plen;
            continue;
        }
        sb_putc(&sb, *p++);
    }
    return sb_detach(&sb);
}

/* Insert `typename ` before dependent qualified names like `OtherTemplate<...T...>::Nested` inside a template body. */
static bool expr_has_tparam(const char *s, size_t len, const BTemplate *tm) {
    for (size_t i = 0; i < len; i++) {
        for (u32 p = 0; p < tm->arity; p++) {
            size_t pl = strlen(tm->param_names[p]);
            if (i + pl <= len && strncmp(s + i, tm->param_names[p], pl) == 0 &&
                (i == 0 || !is_ident_char(s[i - 1])) && (i + pl == len || !is_ident_char(s[i + pl])))
                return true;
        }
    }
    return false;
}

static char *add_dependent_typename(const char *decl, const BTemplate *tm) {
    if (!strstr(decl, ">::")) return xstrdup(decl);
    StrBuf sb = {0};
    const char *p = decl;
    while (*p) {
        if (!is_ident_start(*p)) {
            sb_putc(&sb, *p++);
            continue;
        }
        /* Parse a potentially qualified name ending in `<...>::Ident` */
        const char *start = p;
        const char *q = p;
        bool is_dep = false;
        for (;;) {
            while (is_ident_char(*q)) q++;
            if (*q == '<') {
                const char *lt = q;
                int d = 0;
                while (*q) {
                    if (*q == '<') d++;
                    else if (*q == '>' && --d == 0) {
                        q++;
                        break;
                    }
                    q++;
                }
                if (q[0] == ':' && q[1] == ':' && is_ident_start(q[2]) &&
                    !str_prefix(q + 2, "operator") && expr_has_tparam(lt, (size_t)(q - lt), tm)) {
                    is_dep = true;
                    q += 2;
                    while (is_ident_char(*q)) q++;
                    while (q[0] == ':' && q[1] == ':' && is_ident_start(q[2])) {
                        q += 2;
                        while (is_ident_char(*q)) q++;
                    }
                }
                break;
            }
            if (q[0] == ':' && q[1] == ':' && is_ident_start(q[2])) {
                q += 2;
                continue;
            }
            break;
        }
        if (is_dep) {
            /* Check if already preceded by `typename `, `class `, `struct `, `union `, or `enum ` */
            bool has_kw = false;
            static const char *const KWS[] = {"typename ", "class ", "struct ", "union ", "enum "};
            for (size_t ki = 0; ki < COUNTOF(KWS); ki++) {
                size_t kl = strlen(KWS[ki]);
                if (sb.len >= kl && strncmp(sb.data + sb.len - kl, KWS[ki], kl) == 0 &&
                    (sb.len == kl || !is_ident_char(sb.data[sb.len - kl - 1]))) {
                    has_kw = true;
                    break;
                }
            }
            if (!has_kw) sb_puts(&sb, "typename ");
            sb_append(&sb, start, (size_t)(q - start));
            p = q;
        } else {
            while (is_ident_char(*p)) sb_putc(&sb, *p++);
        }
    }
    return sb_detach(&sb);
}

static void emit_template(Bank *b, const BTemplate *tm, Writer *w) {
    if (tm->has_explicit_specs && tm->inst_rows.len) {
        if (tm->guess_reason) put_line(w, "// guess: %s: %s", tm->base_name, tm->guess_reason);
        put_line(w, "// pdbx: class template explicit specialisation (%zu instance in PDB)", tm->inst_rows.len);
        emit_ns_open(w, tm->ns);

        StrBuf tline = {0};
        sb_puts(&tline, "template <");
        for (u32 s = 0; s < tm->arity; s++) {
            const char *pk = (tm->is_bool_nontype && tm->is_bool_nontype[s]) ? "bool"
                             : tm->is_nontype[s]                             ? "int"
                                                                             : "typename";
            sb_printf(&tline, "%s%s %s", s ? ", " : "", pk, tm->param_names[s]);
        }
        sb_printf(&tline, "> %s %s;", tm->kw, tm->short_name);
        put_line(w, "%s", sb_cstr(&tline));
        sb_free(&tline);

        put_line(w, "template <>");
        U32Map emitted_nested = {0};
        emit_udt(b, tm->inst_rows.data[0], w, 0, *tm->ns != 0, true, &emitted_nested);
        umap_free(&emitted_nested);
        emit_ns_close(w, tm->ns);
        return;
    }

    if (tm->guess_reason) put_line(w, "// guess: %s: %s", tm->base_name, tm->guess_reason);
    put_line(w, "// pdbx: class template (%zu instances in PDB)%s", tm->inst_rows.len,
             tm->omitted_methods ? "; trait-varying methods omitted" : "");
    emit_ns_open(w, tm->ns);

    StrBuf sp = {0};
    sb_printf(&sp, "%s<", tm->base_name);
    for (u32 s = 0; s < tm->arity; s++) sb_printf(&sp, "%s%s", s ? ", " : "", tm->param_names[s]);
    sb_puts(&sp, ">::");
    char *self_prefix = sb_detach(&sp);

    StrBuf tline = {0};
    sb_puts(&tline, "template <");
    for (u32 s = 0; s < tm->arity; s++) {
        const char *pk = (tm->is_bool_nontype && tm->is_bool_nontype[s]) ? "bool"
                         : tm->is_nontype[s]                             ? "int"
                                                                         : "typename";
        sb_printf(&tline, "%s%s %s", s ? ", " : "", pk, tm->param_names[s]);
    }
    sb_putc(&tline, '>');
    put_line(w, "%s", sb_cstr(&tline));
    sb_free(&tline);

    StrBuf head = {0};
    sb_printf(&head, "%s %s", tm->kw, tm->short_name);
    for (size_t i = 0; i < tm->bases.len; i++)
        sb_printf(&head, "%s%s", i ? ", " : " : ", tm->bases.data[i].decl);
    put_line(w, "%s {", sb_cstr(&head));
    sb_free(&head);

    const char *access = strcmp(tm->kw, "class") == 0 ? "private" : "public";
    for (size_t i = 0; i < tm->entries.len; i++) {
        const GenEntry *ge = &tm->entries.data[i];
        if (ge->access && strcmp(ge->access, access) != 0) {
            put_line(w, "%s:", ge->access);
            access = ge->access;
        }
        char *stripped = strip_self_qual(ge->decl, self_prefix);
        char *clean = add_dependent_typename(stripped, tm);
        free(stripped);
        if (ge->kind_id == 3) {
            if (ge->has_bitpos) put_line(w, "    /* 0x%04X:%u */ %s;", ge->offset, ge->bitpos, clean);
            else put_line(w, "    /* 0x%04X */ %s;", ge->offset, clean);
        } else if (ge->comment) {
            put_line(w, "    %s; // %s", clean, ge->comment);
        } else {
            put_line(w, "    %s;", clean);
        }
        free(clean);
    }
    free(self_prefix);
    if (tm->omitted_methods)
        put_line(w, "    // pdbx: omitted %u method(s) with varying/trait-dependent signatures", tm->omitted_methods);
    put_line(w, "};");
    emit_ns_close(w, tm->ns);
}

static int cmp_strp(const void *a, const void *b) { return strcmp(*(const char *const *)a, *(const char *const *)b); }

/* True when including header `hi` will actually provide a definition of `dn` (existing src\ headers may be
 * partial stubs that omit some types the PDB assigns to them). */
static bool hdr_defines_name(const Bank *b, u32 hi, const char *dn) {
    if (!b->hdrs.data[hi].exists_src) return true;
    u64 *ti = smap_get(&b->type_by_name, dn);
    if (ti) return b->types.data[*ti - 1].already_in_src;
    u64 *tmi = smap_get(&b->tmpl_by_base, dn);
    if (tmi) return b->tmpls.data[*tmi - 1].already_in_src;
    return smap_get(&b->src_def_map, dn) != NULL;
}

/* Generate the complete C++ source of header `hi`. Also appends its project #include dependencies (header indices)
 * to `out_inc_hdrs` when non-NULL. */
static char *generate_header(Bank *b, u32 hi, U32Vec *out_inc_hdrs) {
    const BHdr *h = &b->hdrs.data[hi];
    Writer w = {{0}, 1};
    put_line(&w, "#pragma once");

    /* Paired Asura\PC-CLI\X forwarding header */
    if (h->pc_partner >= 0) {
        const BHdr *pc = &b->hdrs.data[h->pc_partner];
        char *target = pccli_forward_target(pc->rel_cased);
        put_line(&w, "");
        put_line(&w, "#include \"%s\"", target);
        free(target);
        if (out_inc_hdrs) vec_push(out_inc_hdrs, (u32)h->pc_partner);
        return sb_detach(&w.out);
    }

    /* Collect active types (not already in src\) and generalized templates in this header. */
    U32Vec active_types = {0};
    for (size_t i = 0; i < h->types.len; i++) {
        u32 tid = h->types.data[i];
        if (!b->types.data[tid].already_in_src) vec_push(&active_types, tid);
    }
    U32Vec active_tmpls = {0}, omitted_tmpls = {0};
    for (size_t i = 0; i < h->tmpls.len; i++) {
        u32 tmid = h->tmpls.data[i];
        if (b->tmpls.data[tmid].already_in_src) continue;
        if (b->tmpls.data[tmid].generalized || b->tmpls.data[tmid].has_explicit_specs) vec_push(&active_tmpls, tmid);
        else vec_push(&omitted_tmpls, tmid);
    }

    /* Per-item dependency sets (for topological sort within the header + header-level includes/fwds) */
    size_t nitems = active_types.len + active_tmpls.len;
    DepSet *item_deps = xcalloc(nitems + 1, sizeof *item_deps);
    StrMap item_by_name = {0}; /* type/template name -> item index + 1 */
    for (size_t i = 0; i < active_types.len; i++) {
        const BType *bt = &b->types.data[active_types.data[i]];
        smap_set(&item_by_name, bt->name, (u64)i + 1);
        U32Map vis = {0};
        collect_udt_deps(b, bt->type_row, bt->name, &item_deps[i], &vis);
        umap_free(&vis);
    }
    for (size_t i = 0; i < active_tmpls.len; i++) {
        const BTemplate *tm = &b->tmpls.data[active_tmpls.data[i]];
        smap_set(&item_by_name, tm->base_name, (u64)(active_types.len + i) + 1);
        collect_tmpl_deps(b, tm, &item_deps[active_types.len + i]);
    }

    /* Topological sort of items within this header (Kahn's algorithm on intra-header complete dependencies). */
    u32 *indeg = xcalloc(nitems + 1, sizeof *indeg);
    U32Vec *adj = xcalloc(nitems + 1, sizeof *adj);
    for (size_t i = 0; i < nitems; i++) {
        const StrMap *cm = &item_deps[i].complete;
        for (size_t s = 0; s < cm->cap; s++) {
            if (!cm->slots[s].key) continue;
            u64 *dep_idx = smap_get(&item_by_name, cm->slots[s].key);
            if (!dep_idx || *dep_idx - 1 == i) continue;
            vec_push(&adj[*dep_idx - 1], (u32)i);
            indeg[i]++;
        }
    }
    u8 *placed = xcalloc(nitems + 1, 1);
    U32Vec order = {0};
    for (size_t step = 0; step < nitems; step++) {
        i64 pick = -1;
        for (size_t i = 0; i < nitems; i++) {
            if (placed[i] || indeg[i]) continue;
            if (pick < 0) {
                pick = (i64)i;
            } else {
                /* Prefer enums first, then earlier inline line, then alphabetical */
                bool a_enum = (size_t)pick < active_types.len && b->types.data[active_types.data[pick]].is_enum;
                bool b_enum = i < active_types.len && b->types.data[active_types.data[i]].is_enum;
                u32 al = (size_t)pick < active_types.len ? b->types.data[active_types.data[pick]].first_line : UINT32_MAX;
                u32 bl = i < active_types.len ? b->types.data[active_types.data[i]].first_line : UINT32_MAX;
                if (!al) al = UINT32_MAX;
                if (!bl) bl = UINT32_MAX;
                const char *an = (size_t)pick < active_types.len ? b->types.data[active_types.data[pick]].name
                                                                 : b->tmpls.data[active_tmpls.data[pick - active_types.len]].base_name;
                const char *bn = i < active_types.len ? b->types.data[active_types.data[i]].name
                                                      : b->tmpls.data[active_tmpls.data[i - active_types.len]].base_name;
                if (b_enum != a_enum ? b_enum : bl != al ? bl < al : strcmp(bn, an) < 0) pick = (i64)i;
            }
        }
        if (pick < 0) {
            /* Break any intra-header cycle deterministically */
            for (size_t i = 0; i < nitems; i++)
                if (!placed[i]) {
                    pick = (i64)i;
                    break;
                }
        }
        placed[pick] = 1;
        vec_push(&order, (u32)pick);
        for (size_t k = 0; k < adj[pick].len; k++) indeg[adj[pick].data[k]]--;
    }

    /* Map item index -> position in emitted order (to detect forward decls needed for later same-file types) */
    u32 *pos_of = xcalloc(nitems + 1, sizeof *pos_of);
    for (size_t p = 0; p < order.len; p++) pos_of[order.data[p]] = (u32)p;

    /* Aggregate SDK #includes, project #includes, and forward declarations */
    StrMap sdk_set = {0}, inc_set = {0}, fwd_set = {0};
    U32Map inc_hdr_set = {0};
    for (size_t p = 0; p < order.len; p++) {
        u32 idx = order.data[p];
        const DepSet *ds = &item_deps[idx];
        for (size_t s = 0; s < ds->sdk_hdrs.cap; s++)
            if (ds->sdk_hdrs.slots[s].key) smap_set(&sdk_set, ds->sdk_hdrs.slots[s].key, 1);
        for (size_t s = 0; s < ds->complete.cap; s++) {
            const char *dn = ds->complete.slots[s].key;
            if (!dn) continue;
            u64 *local = smap_get(&item_by_name, dn);
            if (local) continue; /* defined in this header */
            i32 oh = owner_of_name(b, dn);
            if (oh >= 0 && (u32)oh != hi) {
                /* Skip PCH headers: Sniper2_PC_PCH.h is forced in */
                if (!b->hdrs.data[oh].pch) {
                    smap_set(&inc_set, b->hdrs.data[oh].inc_path, 1);
                    umap_set(&inc_hdr_set, (u32)oh, 1);
                }
            }
        }
        for (size_t s = 0; s < ds->fwd.cap; s++) {
            const char *dn = ds->fwd.slots[s].key;
            if (!dn) continue;
            u64 *local = smap_get(&item_by_name, dn);
            if (local) {
                /* Only forward-declare a same-file type if it is defined AFTER item idx! */
                if (pos_of[*local - 1] > p) smap_set(&fwd_set, dn, 1);
                continue;
            }
            i32 oh = owner_of_name(b, dn);
            if (oh >= 0 && (u32)oh != hi && umap_get(&inc_hdr_set, (u32)oh) && hdr_defines_name(b, (u32)oh, dn))
                continue; /* already #included */
            smap_set(&fwd_set, dn, 1);
        }
    }

    if (out_inc_hdrs) {
        for (size_t s = 0; s < inc_hdr_set.cap; s++)
            if (inc_hdr_set.slots[s].used) vec_push(out_inc_hdrs, inc_hdr_set.slots[s].key);
    }

    /* Emit SDK #includes */
    StrList sdk_list = {0};
    for (size_t s = 0; s < sdk_set.cap; s++)
        if (sdk_set.slots[s].key) vec_push(&sdk_list, xstrdup(sdk_set.slots[s].key));
    if (sdk_list.len) {
        qsort(sdk_list.data, sdk_list.len, sizeof *sdk_list.data, cmp_strp);
        put_line(&w, "");
        for (size_t i = 0; i < sdk_list.len; i++) put_line(&w, "#include <%s>", sdk_list.data[i]);
    }
    strlist_free(&sdk_list);

    /* Emit project #includes */
    StrList inc_list = {0};
    for (size_t s = 0; s < inc_set.cap; s++)
        if (inc_set.slots[s].key) vec_push(&inc_list, xstrdup(inc_set.slots[s].key));
    if (inc_list.len) {
        qsort(inc_list.data, inc_list.len, sizeof *inc_list.data, cmp_strp);
        put_line(&w, "");
        for (size_t i = 0; i < inc_list.len; i++) put_line(&w, "#include \"%s\"", inc_list.data[i]);
    }
    strlist_free(&inc_list);

    /* Emit forward declarations (types and generalized templates) */
    StrList fwd_list = {0};
    for (size_t s = 0; s < fwd_set.cap; s++) {
        const char *dn = fwd_set.slots[s].key;
        if (!dn) continue;
        /* Skip if its owner header was already #included and defines it */
        i32 oh = owner_of_name(b, dn);
        if (oh >= 0 && (u32)oh != hi && umap_get(&inc_hdr_set, (u32)oh) && hdr_defines_name(b, (u32)oh, dn)) continue;
        vec_push(&fwd_list, xstrdup(dn));
    }
    if (fwd_list.len) {
        qsort(fwd_list.data, fwd_list.len, sizeof *fwd_list.data, cmp_strp);
        put_line(&w, "");
        for (size_t i = 0; i < fwd_list.len; i++) {
            const char *dn = fwd_list.data[i];
            u64 *tmi = smap_get(&b->tmpl_by_base, dn);
            if (tmi) {
                const BTemplate *tm = &b->tmpls.data[*tmi - 1];
                if (!tm->has_fwd_arity) continue;
                StrBuf tb = {0};
                sb_ns_wrap_open(&tb, tm->ns);
                sb_puts(&tb, "template <");
                for (u32 s = 0; s < tm->arity; s++) {
                    const char *pk = (tm->is_bool_nontype && tm->is_bool_nontype[s]) ? "bool"
                                     : tm->is_nontype[s]                             ? "int"
                                                                                     : "typename";
                    sb_printf(&tb, "%s%s %s", s ? ", " : "", pk, tm->param_names[s]);
                }
                sb_printf(&tb, "> %s %s;", tm->kw, tm->short_name);
                sb_ns_wrap_close(&tb, tm->ns);
                put_line(&w, "%s", sb_cstr(&tb));
                sb_free(&tb);
                continue;
            }
            u64 *kwv = smap_get(&b->udt_kw_map, dn);
            if (kwv && *kwv == 4) continue; /* cannot forward-declare enum in C++03 */
            const char *kw = !kwv ? "class" : *kwv == 1 ? "class" : *kwv == 3 ? "union" : "struct";
            const char *last = last_comp(dn);
            if (last > dn) {
                char *ns = xstrndup(dn, (size_t)(last - dn - 2));
                /* Never emit invalid "namespace OuterClass { ... }" if parent is a UDT */
                if (!smap_get(&b->all_udt, ns)) {
                    StrBuf fb = {0};
                    sb_ns_wrap_open(&fb, ns);
                    sb_printf(&fb, "%s %s;", kw, last);
                    sb_ns_wrap_close(&fb, ns);
                    put_line(&w, "%s", sb_cstr(&fb));
                    sb_free(&fb);
                }
                free(ns);
            } else {
                put_line(&w, "%s %s;", kw, dn);
            }
        }
    }
    strlist_free(&fwd_list);

    /* Emit type & template definitions in topological order */
    for (size_t p = 0; p < order.len; p++) {
        u32 idx = order.data[p];
        put_line(&w, "");
        if (idx < active_types.len) {
            const BType *bt = &b->types.data[active_types.data[idx]];
            if (bt->guess_reason) put_line(&w, "// guess: %s: %s", bt->name, bt->guess_reason);
            emit_ns_open(&w, bt->ns);
            U32Map emitted_nested = {0};
            emit_udt(b, bt->type_row, &w, 0, *bt->ns != 0, true, &emitted_nested);
            umap_free(&emitted_nested);
            emit_ns_close(&w, bt->ns);
        } else {
            const BTemplate *tm = &b->tmpls.data[active_tmpls.data[idx - active_types.len]];
            emit_template(b, tm, &w);
        }
    }

    if (omitted_tmpls.len) {
        put_line(&w, "");
        put_line(&w, "// pdbx: class templates owned here that were not generalised:");
        for (size_t i = 0; i < omitted_tmpls.len; i++) {
            const BTemplate *tm = &b->tmpls.data[omitted_tmpls.data[i]];
            put_line(&w, "//   %s (%zu instance%s: %s)", tm->base_name, tm->inst_rows.len,
                     tm->inst_rows.len == 1 ? "" : "s", tm->omit_reason ? tm->omit_reason : "unsupported");
        }
    }

    for (size_t i = 0; i < nitems; i++) {
        dep_free(&item_deps[i]);
        vec_free(&adj[i]);
    }
    free(item_deps), free(adj), free(indeg), free(placed), free(pos_of);
    vec_free(&order), vec_free(&active_types), vec_free(&active_tmpls), vec_free(&omitted_tmpls);
    smap_free(&item_by_name), smap_free(&sdk_set), smap_free(&inc_set), smap_free(&fwd_set);
    umap_free(&inc_hdr_set);
    return sb_detach(&w.out);
}

/* ---- Selection, CLI & reporting -------------------------------------------------------------------------------- */

static const Bank *g_sort_bank;
static int cmp_hdr_rank(const void *a, const void *b) {
    const BHdr *x = &g_sort_bank->hdrs.data[*(const u32 *)a];
    const BHdr *y = &g_sort_bank->hdrs.data[*(const u32 *)b];
    if (x->nunits != y->nunits) return x->nunits > y->nunits ? -1 : 1;
    if (x->nreaders != y->nreaders) return x->nreaders > y->nreaders ? -1 : 1;
    return strcmp(x->lower, y->lower);
}

static void bank_free(Bank *b) {
    if (b->have_paths) pathmap_free(&b->paths);
    sdk_index_free(&b->sdk);
    rules_typedefs_free(&b->src_defs);
    for (size_t i = 0; i < b->nmods; i++) vec_free(&b->mod_files[i]);
    free(b->mod_files), free(b->is_cand_unit), free(b->uses_pch);
    strlist_free(&b->mod_src);
    smap_free(&b->src_set);
    for (size_t i = 0; i < b->dir_case.cap; i++)
        if (b->dir_case.slots[i].key) free((void *)(uintptr_t)b->dir_case.slots[i].value);
    smap_free(&b->dir_case);
    for (size_t i = 0; i < b->hdrs.len; i++) {
        BHdr *h = &b->hdrs.data[i];
        free(h->lower), free(h->rel_lower), free(h->rel_cased), free(h->inc_path), free(h->src_path);
        vec_free(&h->types), vec_free(&h->tmpls);
    }
    vec_free(&b->hdrs);
    smap_free(&b->hdr_by_lower), smap_free(&b->hdr_by_rel);
    smap_free(&b->all_udt), smap_free(&b->udt_kw_map), smap_free(&b->udt_size_map), smap_free(&b->src_def_map);
    smap_free(&b->nested_map);
    for (size_t i = 0; i < b->nested_lists.len; i++) vec_free(&b->nested_lists.data[i]);
    vec_free(&b->nested_lists);
    for (size_t i = 0; i < b->types.len; i++) {
        BType *bt = &b->types.data[i];
        free(bt->name), free(bt->ns), free(bt->short_name), free(bt->kw), free(bt->src_file), free(bt->guess_reason);
        vec_free(&bt->cands), vec_free(&bt->readers), vec_free(&bt->nested_types);
    }
    vec_free(&b->types);
    smap_free(&b->type_by_name);
    for (size_t i = 0; i < b->tmpls.len; i++) {
        BTemplate *tm = &b->tmpls.data[i];
        free(tm->base_name), free(tm->ns), free(tm->short_name), free(tm->kw), free(tm->src_file),
            free(tm->guess_reason), free(tm->omit_reason);
        vec_free(&tm->inst_rows), strlist_free(&tm->inst_names), vec_free(&tm->readers);
        for (u32 s = 0; s < tm->arity; s++) free(tm->param_names[s]);
        free(tm->param_names), free(tm->is_nontype), free(tm->is_bool_nontype), free(tm->slot_by_value);
        for (size_t k = 0; k < tm->bases.len; k++)
            free(tm->bases.data[k].decl), free(tm->bases.data[k].type_only), free(tm->bases.data[k].access);
        for (size_t k = 0; k < tm->entries.len; k++)
            free(tm->entries.data[k].decl), free(tm->entries.data[k].type_only), free(tm->entries.data[k].access),
                free(tm->entries.data[k].comment);
        vec_free(&tm->bases), vec_free(&tm->entries);
        strlist_free(&tm->complete_deps), strlist_free(&tm->fwd_deps);
    }
    vec_free(&b->tmpls);
    smap_free(&b->tmpl_by_base), smap_free(&b->func_lookup), smap_free(&b->primary_vtable);
    for (size_t i = 0; i < b->word_case.cap; i++)
        if (b->word_case.slots[i].key) free((void *)(uintptr_t)b->word_case.slots[i].value);
    smap_free(&b->word_case);
    strlist_free(&b->cased_names);
    smap_free(&b->src_virt_cache);
    smap_free(&b->src_virt_files);
    free(b->src_dir), free(b->proj_root);
}

static int bank_usage(void) {
    fprintf(stderr, "usage: pdbx.exe header --bank [--top N | --all | <path>...]\n"
                    "                              [--out <folder>] [--dry-run] [--verify] [--jobs N]\n");
    return 2;
}

/* Break complete-dependency include cycles caused by Tier-2/Tier-3 guessed types:
 * if header H1 needs guessed type T (currently owned by H2) complete, and H2 transitively needs H1 complete,
 * move T into H1 (when H1 does not exist in src\ and is not a PCH header) so the include graph becomes a DAG. */
static bool hdr_reaches(const U32Vec *adj, size_t nhdrs, u32 start, u32 target) {
    if (start == target) return true;
    u8 *vis = xcalloc(nhdrs + 1, 1);
    U32Vec q = {0};
    vis[start] = 1;
    vec_push(&q, start);
    bool found = false;
    for (size_t i = 0; i < q.len && !found; i++) {
        u32 u = q.data[i];
        for (size_t k = 0; k < adj[u].len; k++) {
            u32 v = adj[u].data[k];
            if (v == target) {
                found = true;
                break;
            }
            if (!vis[v]) {
                vis[v] = 1;
                vec_push(&q, v);
            }
        }
    }
    vec_free(&q);
    free(vis);
    return found;
}

static void bank_break_cycles(Bank *b) {
    u8 *moved_type = xcalloc(b->types.len + 1, 1);
    for (int iter = 0; iter < 512; iter++) {
        /* Build header -> header complete dependency graph, track which directed edges (H1 -> H2) are locked by
         * at least one unmovable dependency (Tier 1 / src / template / already-moved), and collect movable guessed
         * edges. */
        U32Vec *adj = xcalloc(b->hdrs.len + 1, sizeof *adj);
        U32Map *locked_edge = xcalloc(b->hdrs.len + 1, sizeof *locked_edge);
        typedef struct {
            u32 from_hdr, to_hdr, tid;
            bool is_tier3;
        } GuessedEdge;
        VEC(GuessedEdge) edges = {0};

        for (size_t hi = 0; hi < b->hdrs.len; hi++) {
            const BHdr *h = &b->hdrs.data[hi];
            if (h->pc_partner >= 0 || h->pch) continue;
            DepSet ds = {0};
            for (size_t k = 0; k < h->types.len; k++) {
                const BType *bt = &b->types.data[h->types.data[k]];
                if (bt->already_in_src) continue;
                U32Map vis = {0};
                collect_udt_deps(b, bt->type_row, bt->name, &ds, &vis);
                umap_free(&vis);
            }
            for (size_t k = 0; k < h->tmpls.len; k++) {
                const BTemplate *tm = &b->tmpls.data[h->tmpls.data[k]];
                if (!tm->already_in_src && (tm->generalized || tm->has_explicit_specs)) collect_tmpl_deps(b, tm, &ds);
            }
            U32Map seen_to = {0};
            for (size_t s = 0; s < ds.complete.cap; s++) {
                const char *dn = ds.complete.slots[s].key;
                if (!dn) continue;
                i32 oh = owner_of_name(b, dn);
                if (oh < 0 || (u32)oh == hi || b->hdrs.data[oh].pch) continue;
                if (!umap_get(&seen_to, (u32)oh)) {
                    umap_set(&seen_to, (u32)oh, 1);
                    vec_push(&adj[hi], (u32)oh);
                }
                u64 *ti = smap_get(&b->type_by_name, dn);
                bool movable = false;
                if (ti) {
                    u32 tid = (u32)(*ti - 1);
                    const BType *dep = &b->types.data[tid];
                    if (!dep->already_in_src && !moved_type[tid] &&
                        (dep->tier == OWN_NARROWEST || dep->tier == OWN_CPP) && !b->hdrs.data[hi].exists_src) {
                        GuessedEdge e = {(u32)hi, (u32)oh, tid, dep->tier == OWN_NARROWEST};
                        vec_push(&edges, e);
                        movable = true;
                    }
                }
                if (!movable) umap_set(&locked_edge[hi], (u32)oh, 1);
            }
            umap_free(&seen_to);
            dep_free(&ds);
        }

        /* Find a breakable cycle edge (from_hdr -> to_hdr not locked by an unmovable dep; prefer Tier-3 over Tier-2)
         * and move the guessed type into from_hdr. */
        bool moved = false;
        for (int pass = 0; pass < 2 && !moved; pass++) {
            for (size_t e = 0; e < edges.len; e++) {
                const GuessedEdge *ge = &edges.data[e];
                if (pass == 0 && !ge->is_tier3) continue;
                if (umap_get(&locked_edge[ge->from_hdr], ge->to_hdr)) continue;
                if (!hdr_reaches(adj, b->hdrs.len, ge->to_hdr, ge->from_hdr)) continue;
                /* Move BType ge->tid from ge->to_hdr to ge->from_hdr! */
                BType *bt = &b->types.data[ge->tid];
                BHdr *old_h = &b->hdrs.data[ge->to_hdr];
                for (size_t k = 0; k < old_h->types.len; k++) {
                    if (old_h->types.data[k] == ge->tid) {
                        old_h->types.data[k] = old_h->types.data[--old_h->types.len];
                        break;
                    }
                }
                bt->owner = (i32)ge->from_hdr;
                moved_type[ge->tid] = 1;
                vec_push(&b->hdrs.data[ge->from_hdr].types, ge->tid);
                char *old_r = bt->guess_reason;
                bt->guess_reason = xprintf("%s; moved here to break include cycle with %s",
                                           old_r ? old_r : "inferred", path_basename(old_h->rel_cased));
                free(old_r);
                moved = true;
                break;
            }
        }
        for (size_t hi = 0; hi < b->hdrs.len; hi++) {
            vec_free(&adj[hi]);
            umap_free(&locked_edge[hi]);
        }
        free(adj), free(locked_edge);
        vec_free(&edges);
        if (!moved) break;
    }
    free(moved_type);
}

int cmd_header_bank(Tables *ts, int argc, char **argv) {
    u32 top = 400, jobs = 0;
    bool has_top = false, all = false, dry_run = false, verify = false;
    const char *out_arg = NULL;
    StrList pats = {0};

    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--bank") == 0) continue;
        else if (strcmp(argv[i], "--top") == 0 && i + 1 < argc) {
            if (!str_parse_u32(argv[++i], &top)) {
                strlist_free(&pats);
                return bank_usage();
            }
            has_top = true;
        } else if (strcmp(argv[i], "--all") == 0) all = true;
        else if (strcmp(argv[i], "--dry-run") == 0) dry_run = true;
        else if (strcmp(argv[i], "--verify") == 0) verify = true;
        else if (strcmp(argv[i], "--out") == 0 && i + 1 < argc) out_arg = argv[++i];
        else if (strcmp(argv[i], "--jobs") == 0 && i + 1 < argc) {
            if (!str_parse_u32(argv[++i], &jobs) || jobs > 64) {
                strlist_free(&pats);
                return bank_usage();
            }
        } else if (argv[i][0] == '-') {
            strlist_free(&pats);
            return bank_usage();
        } else {
            vec_push(&pats, xstrdup(argv[i]));
        }
    }
    if ((has_top && all) || (has_top && pats.len) || (all && pats.len)) {
        strlist_free(&pats);
        return bank_usage();
    }

    Bank b;
    bank_init(&b, ts);
    bank_resolve_owners(&b);
    for (size_t i = 0; i < b.tmpls.len; i++) generalize_template(&b, &b.tmpls.data[i]);
    bank_break_cycles(&b);

    /* Select target headers */
    if (all) {
        for (size_t i = 0; i < b.hdrs.len; i++) b.hdrs.data[i].selected = true;
    } else if (pats.len) {
        for (size_t p = 0; p < pats.len; p++) {
            char *want = path_normalise(pats.data[p]);
            U32Vec exact = {0}, base = {0}, like = {0};
            for (size_t i = 0; i < b.hdrs.len; i++) {
                const BHdr *h = &b.hdrs.data[i];
                if (str_ieq(h->lower, want) || str_ieq(h->rel_lower, want) ||
                    (str_iprefix(want, "src\\") && str_ieq(h->rel_lower, want + 4)))
                    vec_push(&exact, (u32)i);
                else if (str_ieq(path_basename(h->lower), want)) vec_push(&base, (u32)i);
                else if (name_matches(pats.data[p], h->lower) || name_matches(want, h->lower)) vec_push(&like, (u32)i);
            }
            U32Vec *hits = exact.len ? &exact : base.len ? &base : &like;
            if (!hits->len) fprintf(stderr, "pdbx: warning: no header matches %s\n", pats.data[p]);
            for (size_t k = 0; k < hits->len; k++) b.hdrs.data[hits->data[k]].selected = true;
            vec_free(&exact), vec_free(&base), vec_free(&like);
            free(want);
        }
    } else {
        /* Default / --top N: rank missing non-PCH headers by unit count (same as pick --missing-headers). */
        U32Vec ranked = {0};
        for (size_t i = 0; i < b.hdrs.len; i++) {
            const BHdr *h = &b.hdrs.data[i];
            if (!h->exists_src && !h->pch && h->nunits) vec_push(&ranked, (u32)i);
        }
        g_sort_bank = &b;
        qsort(ranked.data, ranked.len, sizeof *ranked.data, cmp_hdr_rank);
        for (size_t i = 0; i < ranked.len && i < top; i++) b.hdrs.data[ranked.data[i]].selected = true;
        vec_free(&ranked);
    }

    /* Transitive closure: pair PC-CLI/PC headers and pull in complete-type #include dependencies. */
    U32Vec queue = {0};
    u8 *in_set = xcalloc(b.hdrs.len + 1, 1);
    for (size_t i = 0; i < b.hdrs.len; i++) {
        if (b.hdrs.data[i].selected) {
            in_set[i] = 1;
            vec_push(&queue, (u32)i);
        }
    }
    char **contents = xcalloc(b.hdrs.len + 1, sizeof *contents);
    for (size_t q = 0; q < queue.len; q++) {
        u32 hi = queue.data[q];
        BHdr *h = &b.hdrs.data[hi];
        /* Pair PC <-> PC-CLI */
        if (h->pc_partner >= 0 && !in_set[h->pc_partner]) {
            in_set[h->pc_partner] = 1;
            b.hdrs.data[h->pc_partner].pulled_in = true;
            vec_push(&queue, (u32)h->pc_partner);
        }
        if (h->pccli_partner >= 0 && !in_set[h->pccli_partner]) {
            in_set[h->pccli_partner] = 1;
            b.hdrs.data[h->pccli_partner].pulled_in = true;
            vec_push(&queue, (u32)h->pccli_partner);
        }
        if (h->exists_src) continue;
        U32Vec deps = {0};
        contents[hi] = generate_header(&b, hi, &deps);
        for (size_t d = 0; d < deps.len; d++) {
            u32 di = deps.data[d];
            if (!in_set[di] && !b.hdrs.data[di].exists_src) {
                in_set[di] = 1;
                b.hdrs.data[di].pulled_in = true;
                vec_push(&queue, di);
            }
        }
        vec_free(&deps);
    }

    /* Determine output folder */
    char *out_dir = out_arg ? fs_abspath(out_arg) : xstrdup(b.src_dir);
    u32 n_written = 0, n_selected = 0, n_pulled = 0, n_types_written = 0, n_tmpls_written = 0;
    u32 n_guessed_types = 0, n_exact_types = 0;
    VEC(VerifyItem) vitems = {0};

    for (size_t i = 0; i < b.hdrs.len; i++) {
        const BHdr *h = &b.hdrs.data[i];
        if (!in_set[i] || h->exists_src) continue;
        if (h->selected) n_selected++;
        else n_pulled++;
        n_written++;
        for (size_t k = 0; k < h->types.len; k++) {
            const BType *bt = &b.types.data[h->types.data[k]];
            if (bt->already_in_src) continue;
            n_types_written++;
            if (bt->guess_reason) n_guessed_types++;
            else n_exact_types++;
        }
        for (size_t k = 0; k < h->tmpls.len; k++) {
            const BTemplate *tm = &b.tmpls.data[h->tmpls.data[k]];
            if (tm->already_in_src || (!tm->generalized && !tm->has_explicit_specs)) continue;
            n_tmpls_written++;
            if (tm->guess_reason) n_guessed_types++;
            else n_exact_types++;
        }
        char *dest = path_join(out_dir, h->rel_cased);
        if (!dry_run) {
            char *pdir = path_dirname(dest);
            if (!fs_mkdirs(pdir) || !fs_write_atomic(dest, contents[i], strlen(contents[i])))
                fatal("writing %s: %s", dest, err_msg());
            free(pdir);
        }
        /* Only verify non-PC-CLI forwarding headers? Verify ALL written headers (forwarding stubs verify too!). */
        if (verify && !dry_run) {
            VerifyItem vi = {xstrdup(h->inc_path), xstrdup(h->rel_cased), xstrdup(dest), false, NULL};
            vec_push(&vitems, vi);
        }
        free(dest);
    }

    /* Print summary report */
    printf("header --bank: %s%u headers (%u selected, %u transitive/paired); %u types + %u class templates "
           "(%u exact, %u guessed)\n",
           dry_run ? "[dry-run] would write " : "wrote ", n_written, n_selected, n_pulled, n_types_written,
           n_tmpls_written, n_exact_types, n_guessed_types);
    printf("  output folder: %s\n", out_dir);

    /* Global ownership statistics across all project types */
    u32 tot_src = 0, tot_inl = 0, tot_cpp = 0, tot_nar = 0, tot_unowned = 0;
    for (size_t i = 0; i < b.types.len; i++) {
        switch (b.types.data[i].tier) {
        case OWN_SRC: tot_src++; break;
        case OWN_INLINE: tot_inl++; break;
        case OWN_CPP: tot_cpp++; break;
        case OWN_NARROWEST: tot_nar++; break;
        default: tot_unowned++; break;
        }
    }
    u32 tm_gen = 0, tm_omit = 0, tm_src = 0;
    for (size_t i = 0; i < b.tmpls.len; i++) {
        if (b.tmpls.data[i].already_in_src) tm_src++;
        else if (b.tmpls.data[i].generalized || b.tmpls.data[i].has_explicit_specs) tm_gen++;
        else tm_omit++;
    }
    printf("  project types (%zu): %u already in src\\, %u exact (inline), %u guessed (.cpp), %u guessed (narrowest), "
           "%u unowned\n",
           b.types.len, tot_src, tot_inl, tot_cpp, tot_nar, tot_unowned);
    printf("  class templates (%zu): %u already in src\\, %u generalised, %u omitted\n", b.tmpls.len, tm_src, tm_gen,
           tm_omit);

    /* Report existing src\ headers and the types owned by them that are not yet defined in src\ */
    u32 existing_with_pending = 0;
    for (size_t i = 0; i < b.hdrs.len; i++) {
        const BHdr *h = &b.hdrs.data[i];
        if (!h->exists_src) continue;
        u32 missing_t = 0;
        for (size_t k = 0; k < h->types.len; k++)
            if (!b.types.data[h->types.data[k]].already_in_src) missing_t++;
        for (size_t k = 0; k < h->tmpls.len; k++)
            if (!b.tmpls.data[h->tmpls.data[k]].already_in_src &&
                (b.tmpls.data[h->tmpls.data[k]].generalized || b.tmpls.data[h->tmpls.data[k]].has_explicit_specs))
                missing_t++;
        if (!missing_t) continue;
        if (!existing_with_pending++)
            printf("\nexisting files under src\\ (never overwritten; types owned here not yet defined in src\\):\n");
        printf("  %s%s (%u):", h->src_path, h->pch ? " [pch]" : "", missing_t);
        u32 shown = 0;
        for (size_t k = 0; k < h->types.len; k++) {
            const BType *bt = &b.types.data[h->types.data[k]];
            if (bt->already_in_src) continue;
            if (shown++ < 12) printf("%s %s", shown > 1 ? "," : "", bt->name);
        }
        for (size_t k = 0; k < h->tmpls.len; k++) {
            const BTemplate *tm = &b.tmpls.data[h->tmpls.data[k]];
            if (tm->already_in_src || (!tm->generalized && !tm->has_explicit_specs)) continue;
            if (shown++ < 12) printf("%s %s<>", shown > 1 ? "," : "", tm->base_name);
        }
        if (shown > 12) printf(", ... +%u more", shown - 12);
        printf("\n");
    }

    /* Report omitted templates owned by headers in our write set */
    u32 n_omitted_listed = 0;
    for (size_t i = 0; i < b.hdrs.len; i++) {
        const BHdr *h = &b.hdrs.data[i];
        if (!in_set[i] || h->exists_src) continue;
        for (size_t k = 0; k < h->tmpls.len; k++) {
            const BTemplate *tm = &b.tmpls.data[h->tmpls.data[k]];
            if (tm->already_in_src || tm->generalized || tm->has_explicit_specs) continue;
            if (!n_omitted_listed++) printf("\nomitted class templates in written headers:\n");
            printf("  %s  (%s, %zu inst: %s)\n", tm->base_name, h->rel_cased, tm->inst_rows.len,
                   tm->omit_reason ? tm->omit_reason : "unsupported");
        }
    }

    /* Verify written headers if --verify */
    int rc = 0;
    if (verify && dry_run) {
        printf("\nverify: skipped (--dry-run wrote no files)\n");
    } else if (verify && vitems.len) {
        printf("\nverifying %zu headers with VC9 (-W4 -WX, PCH forced in)...\n", vitems.len);
        fflush(stdout);
        if (!bank_verify_headers(out_dir, vitems.data, vitems.len, jobs)) {
            fprintf(stderr, "pdbx: verify setup failed: %s\n", err_msg());
            rc = 1;
        } else {
            u32 pass = 0, fail = 0;
            for (size_t i = 0; i < vitems.len; i++) {
                if (vitems.data[i].ok) pass++;
                else fail++;
            }
            printf("verify: %u passed, %u failed (of %zu)\n", pass, fail, vitems.len);
            if (fail) {
                for (size_t i = 0; i < vitems.len; i++) {
                    if (!vitems.data[i].ok)
                        printf("  FAIL  %-58s  %s\n", vitems.data[i].shown_path,
                               vitems.data[i].first_error ? vitems.data[i].first_error : "");
                }
                rc = 1;
            }
        }
    }

    for (size_t i = 0; i < vitems.len; i++) {
        free(vitems.data[i].include_path);
        free(vitems.data[i].shown_path);
        free(vitems.data[i].abs_path);
        free(vitems.data[i].first_error);
    }
    vec_free(&vitems);
    for (size_t i = 0; i < b.hdrs.len; i++) free(contents[i]);
    free(contents);
    free(in_set);
    vec_free(&queue);
    free(out_dir);
    strlist_free(&pats);
    bank_free(&b);
    return rc;
}

char *bank_strip_decl_top_cv(const char *decl) { return strip_decl_top_cv(decl); }

bool bank_scan_header_const_mask(const char *path, const char *cls, const char *method, size_t nparams, bool is_const,
                                 u64 *out_mask) {
    Bank b;
    memset(&b, 0, sizeof b);
    scan_src_virt_methods(&b, path);
    char *key = xprintf("%s\t%s\t%zu\t%d", cls, method, nparams, is_const ? 1 : 0);
    u64 *v = smap_get(&b.src_virt_cache, key);
    free(key);
    bool found = v != NULL;
    if (out_mask) *out_mask = v ? (*v - 1) : 0;
    smap_free(&b.src_virt_cache);
    smap_free(&b.src_virt_files);
    return found;
}
