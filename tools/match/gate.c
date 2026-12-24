/* The byte gate (match.exe --gate, docs/match.md): every counted function, global and .rtc section of every unit
 * spliced into a copy of the target at its address, its relocations resolved to the target's addresses from our
 * referents; the copy's bytes and its hashes against config/target.json. Then, on request, the progress report
 * in objdiff's report.json format (version 2) for bytematch.dev (docs/progress.md). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "rules.h"
#include "sev2/fs.h"
#include "sev2/hash.h"
#include "sev2/json.h"

typedef struct {
    u32 va, size;
    char *name;     /* "unit: name" */
    bool exact;     /* the spliced bytes equal the target's */
} Splice;

typedef struct {
    i32 mod;
    bool compiled;    /* a unit of src\ compiles to this module */
    bool clean;       /* the unit had no EXTRA (a MERGED pointer is none), no failed claim, no annotation error and no failed .rtc section */
} ModState;

struct Gate {
    Ctx *c;
    u8 *image;       /* the copy of the target file */
    size_t size;
    VEC(Splice) splices;
    U32Map spliced;  /* va -> index + 1 into splices */
    U32Map func_fuzzy; /* function va -> best similarity seen, in hundredths of a percent */
    VEC(ModState) mods;
    StrList failures;
    u32 nunits, funcs, globals, rtcs, vtables, bytes;
    RulesResult rules; /* rules.exe's findings over src\ (docs/rules.md) */
    bool have_rules;
    u32 rule_refused;  /* claimed MATCH functions not spliced: a rule error in their body */
};

Gate *gate_new(Ctx *c) {
    Gate *g = xcalloc(1, sizeof *g);
    g->c = c;
    g->size = c->pe.size;
    g->image = xmalloc(g->size ? g->size : 1);
    memcpy(g->image, c->pe.data, g->size);
    /* the code rules: a claimed function counts only when its body breaks no [match] rule */
    RulesOptions opt = {c->root, NULL, false};
    g->have_rules = rules_check(&opt, NULL, 0, &g->rules);
    if (!g->have_rules) vec_push(&g->failures, xprintf("rules: %s", err_msg()));
    return g;
}

static ModState *mod_state(Gate *g, i32 mod) {
    for (size_t i = 0; i < g->mods.len; i++) {
        if (g->mods.data[i].mod == mod) return &g->mods.data[i];
    }
    ModState *m = vec_push_zero(&g->mods);
    m->mod = mod;
    return m;
}

/* The PDB's folders of the compiler's and the Windows SDK's headers. */
static const char *const TOOLCHAIN_INCLUDES[] = {
    "c:\\program files (x86)\\microsoft visual studio 9.0\\vc\\include\\",
    "c:\\program files\\microsoft sdks\\windows\\v6.0a\\include\\",
};

/* A function that no source can annotate: the compiler made it (`dynamic initializer for ...', `scalar deleting
 * destructor', an implicit member: no line entries), or a header of the toolchain defines it (sqrtf, strchr). It
 * counts when MATCH. */
bool func_auto_counts(const PdbFunc *f) {
    if (strchr(f->name, '`') || !*f->file) return true;
    for (size_t i = 0; i < COUNTOF(TOOLCHAIN_INCLUDES); i++) {
        if (str_iprefix(f->file, TOOLCHAIN_INCLUDES[i])) return true;
    }
    return false;
}

/* Our bytes [sec_offset, + len) of section secno, relocations applied, written to the copy at va. */
static void splice(Gate *g, const char *unit, const Coff *obj, int secno, u32 sec_offset, u32 len, u32 va,
                   const RelocCheck *relocs, size_t nrelocs, const char *name) {
    Ctx *c = g->c;
    Splice *sp = vec_push_zero(&g->splices);
    umap_set(&g->spliced, va, g->splices.len);
    sp->va = va;
    sp->size = len;
    sp->name = xprintf("%s: %s", unit, name);
    const CoffSection *sec = &obj->sections[secno - 1];
    u32 off = 0;
    if (!pe_rva_to_offset(&c->pe, va - c->pe.image_base, &off) || !pe_va_ptr(&c->pe, va, len) || !sec->data ||
        sec_offset + len > sec->raw_size) {
        vec_push(&g->failures, xprintf("%s (0x%08X): not file-backed in the target, or not in our section", sp->name,
                                       va));
        return;
    }
    u8 *buf = xmalloc(len ? len : 1);
    memcpy(buf, sec->data + sec_offset, len);
    bool ok = true;
    for (size_t i = 0; i < nrelocs; i++) {
        u32 value = 0;
        if (!reloc_linked_value(c, obj, secno, sec_offset, va, &relocs[i], &value)) {
            vec_push(&g->failures, xprintf("%s (0x%08X): %s", sp->name, va, err_msg()));
            ok = false;
            continue;
        }
        u32 at = relocs[i].offset;
        buf[at] = (u8)value;
        buf[at + 1] = (u8)(value >> 8);
        buf[at + 2] = (u8)(value >> 16);
        buf[at + 3] = (u8)(value >> 24);
    }
    const u8 *theirs = c->pe.data + off;
    u32 first = len;
    for (u32 i = 0; i < len; i++) {
        if (buf[i] != theirs[i]) {
            first = i;
            break;
        }
    }
    if (ok && first < len) {
        vec_push(&g->failures, xprintf("%s (0x%08X): the spliced bytes differ from the target's at +0x%X (ours %02X, "
                                       "the target's %02X)",
                                       sp->name, va, first, buf[first], theirs[first]));
    }
    sp->exact = ok && first == len;
    memcpy(g->image + off, buf, len);
    free(buf);
    g->bytes += len;
}

void gate_unit(Gate *g, const Unit *u, const Coff *obj, const UnitResult *r, int unit_rc) {
    g->nunits++;
    ModState *ms = mod_state(g, u->mod->mod);
    ms->compiled = true;
    ms->clean = unit_rc == 0;
    for (size_t i = 0; i < r->nfuncs; i++) {
        const FuncResult *f = &r->funcs[i];
        if (f->status == ST_EXTRA && !f->shared) ms->clean = false;
        if (!f->pdb || f->status == ST_MISSING) continue;
        u64 *best = umap_put(&g->func_fuzzy, f->va, NULL);
        u64 sim = (u64)(f->similarity * 100.0 + 0.5);
        if (sim > *best) *best = sim;
        if (f->status != ST_MATCH || !(f->claimed || f->instance || func_auto_counts(f->pdb))) continue;
        /* Follow the linker: when the owning module is a unit under src\, only its own copy decides and splices. */
        if (f->shared && unit_exists_for_module(g->c, f->owner)) continue;
        if (umap_get(&g->spliced, f->va)) continue; /* a header's function, compiled by several units */
        /* an INSTANCE has no annotation of its own: the rules of its definition's body apply */
        u32 broken = g->have_rules ? rules_errors_in(&g->rules, f->instance ? f->instance_of : f->va) : 0;
        if (broken) {
            char *why = xprintf("%s (0x%08X): %u code-rule error%s in its body (rules.exe): not spliced; fix them, or "
                                "mark the function // pending:",
                                f->name, f->va, broken, broken == 1 ? "" : "s");
            gate_problem(g, u->rel, why);
            free(why);
            umap_set(&g->spliced, f->va, 0); /* once per function */
            g->rule_refused++;
            continue;
        }
        splice(g, u->rel, obj, f->section, f->sec_offset, f->length, f->va, f->relocs, f->nrelocs, f->name);
        g->funcs++;
    }
    for (size_t i = 0; i < r->ndata; i++) {
        const DataResult *d = &r->data[i];
        if (d->status == ST_EXTRA && !d->shared) ms->clean = false;
        if (d->kind == DATA_RTC && d->status != ST_MATCH) ms->clean = false;
        if (d->status != ST_MATCH || !d->has_target) continue;
        if (d->kind == DATA_GLOBAL && !(d->claimed || d->auto_count)) continue;
        if ((d->kind == DATA_RTC || d->kind == DATA_VTABLE) && !d->claimed) continue;
        if (umap_get(&g->spliced, d->va)) continue;
        if (d->uninit) { /* zero in both (compare.c): nothing to write */
            Splice *sp = vec_push_zero(&g->splices);
            sp->va = d->va;
            sp->size = d->length;
            sp->name = xprintf("%s: %s", u->rel, d->name);
            sp->exact = true;
            umap_set(&g->spliced, d->va, g->splices.len);
        } else {
            splice(g, u->rel, obj, d->section, d->sec_offset, d->length, d->va, d->relocs, d->nrelocs, d->name);
        }
        if (d->kind == DATA_RTC) {
            g->rtcs++;
        } else if (d->kind == DATA_VTABLE) {
            g->vtables++;
        } else {
            g->globals++;
        }
    }
}

void gate_unit_failed(Gate *g, const char *unit, const char *why) {
    g->nunits++;
    gate_problem(g, unit, why);
}

void gate_problem(Gate *g, const char *unit, const char *why) {
    vec_push(&g->failures, xprintf("%s: %s", unit, why));
}

/* ---- the hashes ------------------------------------------------------------------------------------------------- */

static bool check_hashes(Gate *g, const char *copy_path) {
    Config tj;
    if (!config_load(&tj, "target.json")) {
        vec_push(&g->failures, xprintf("config/target.json: %s", err_msg()));
        return false;
    }
    bool ok = true;
    const Json *exe = json_get(tj.json, "exe");
    char hex[65];
    sha256_hex(g->image, g->size, hex);
    const char *want = json_get_str(exe, "sha256");
    printf("gate: the copy %s: SHA-256 %s: %s\n", copy_path, hex,
           want && strcmp(want, hex) == 0 ? "the contract's" : "NOT the contract's");
    if (!want || strcmp(want, hex) != 0) {
        vec_push(&g->failures, xprintf("the copy's SHA-256 is not config/target.json's exe.sha256 (%s)",
                                       want ? want : "missing"));
        ok = false;
    }
    const Json *secs = json_get(exe, "sections");
    StrBuf line = {0};
    for (size_t i = 0; i < json_len(secs); i++) {
        const Json *s = json_at(secs, i);
        const char *name = json_get_str(s, "name"), *sha = json_get_str(s, "sha256");
        const PeSection *ps = name ? pe_section(&g->c->pe, name) : NULL;
        if (!sha || !ps) continue;
        sha256_hex(g->image + ps->raw_offset, ps->raw_size, hex);
        bool same = strcmp(hex, sha) == 0;
        sb_printf(&line, "%s%s %s", line.len ? ", " : "", name, same ? "OK" : "DIFFERS");
        if (!same) {
            vec_push(&g->failures, xprintf("section %s: SHA-256 %s, config/target.json's %s", name, hex, sha));
            ok = false;
        }
    }
    printf("gate: sections: %s\n", sb_cstr(&line));
    sb_free(&line);
    config_free(&tj);
    return ok;
}

/* ---- the progress report ---------------------------------------------------------------------------------------- */

typedef struct {
    double fuzzy_weighted; /* sum of fuzzy percent x code bytes */
    u64 total_code, matched_code, total_data, matched_data, complete_code, complete_data;
    u32 total_functions, matched_functions, total_units, complete_units;
} Measures;

static void measures_add(Measures *a, const Measures *b) {
    a->fuzzy_weighted += b->fuzzy_weighted;
    a->total_code += b->total_code;
    a->matched_code += b->matched_code;
    a->total_data += b->total_data;
    a->matched_data += b->matched_data;
    a->complete_code += b->complete_code;
    a->complete_data += b->complete_data;
    a->total_functions += b->total_functions;
    a->matched_functions += b->matched_functions;
    a->total_units += b->total_units;
    a->complete_units += b->complete_units;
}

static double percent(u64 part, u64 total) { return total ? 100.0 * (double)part / (double)total : 100.0; }

static Json *json_u64str(u64 v) {
    char buf[24];
    snprintf(buf, sizeof buf, "%llu", (unsigned long long)v);
    return json_str(buf);
}

/* objdiff's Measures: uint64 members as strings (protobuf's JSON mapping), percentages 0..100 */
static Json *measures_json(const Measures *m) {
    Json *o = json_object();
    json_set(o, "fuzzy_match_percent",
             json_double(m->total_code ? m->fuzzy_weighted / (double)m->total_code : 100.0));
    json_set(o, "total_code", json_u64str(m->total_code));
    json_set(o, "matched_code", json_u64str(m->matched_code));
    json_set(o, "matched_code_percent", json_double(percent(m->matched_code, m->total_code)));
    json_set(o, "total_data", json_u64str(m->total_data));
    json_set(o, "matched_data", json_u64str(m->matched_data));
    json_set(o, "matched_data_percent", json_double(percent(m->matched_data, m->total_data)));
    json_set(o, "total_functions", json_uint(m->total_functions));
    json_set(o, "matched_functions", json_uint(m->matched_functions));
    json_set(o, "matched_functions_percent", json_double(percent(m->matched_functions, m->total_functions)));
    json_set(o, "complete_code", json_u64str(m->complete_code));
    json_set(o, "complete_code_percent", json_double(percent(m->complete_code, m->total_code)));
    json_set(o, "complete_data", json_u64str(m->complete_data));
    json_set(o, "complete_data_percent", json_double(percent(m->complete_data, m->total_data)));
    json_set(o, "total_units", json_uint(m->total_units));
    json_set(o, "complete_units", json_uint(m->complete_units));
    return o;
}

static const struct {
    const char *prefix, *id, *name;
} CATEGORIES[] = {
    {"Asura/", "asura", "Asura engine"},
    {"Project/SniperV2/", "game", "Sniper Elite V2"},
    {"Project/Axon/", "axon", "Axon"},
    {"Middleware/", "middleware", "Middleware"},
};

static bool spliced_exact(Gate *g, u32 va) {
    const u64 *i = umap_get(&g->spliced, va);
    return i && *i && g->splices.data[*i - 1].exact;
}

static bool write_report(Gate *g, const char *path) {
    Ctx *c = g->c;
    const PdbTables *t = &c->tabs;
    const PeSection *text = pe_section(&c->pe, ".text");
    char *src_prefix = xprintf("%s\\", c->src_dir);
    /* the vtables: data of the module whose copy the linker kept */
    typedef struct {
        i32 mod;
        u32 va, size;
    } Vt;
    VEC(Vt) vts = {0};
    for (size_t i = 0; i < t->npublics; i++) {
        const PdbContrib *pc = str_prefix(t->publics[i].name, "??_7") ? pdbtab_contrib_at(t, t->publics[i].va) : NULL;
        if (!pc) continue;
        Vt v = {pc->mod, pc->va, pc->size};
        vec_push(&vts, v);
    }
    Json *units = json_array();
    Measures total = {0}, cats[COUNTOF(CATEGORIES)] = {0};
    for (size_t mi = 0; mi < t->nmodules; mi++) {
        const PdbModule *pm = &t->modules[mi];
        /* a unit is a .c or .cpp of the project (module 197 is compiled from the PCH header: no unit) */
        if (*pm->library || !*pm->cmd || !(str_isuffix(pm->source, ".cpp") || str_isuffix(pm->source, ".c"))) continue;
        char *mapped = pathmap_apply(&c->paths, pm->source);
        char *norm = mapped ? path_normalise(mapped) : NULL;
        free(mapped);
        if (!norm || !str_iprefix(norm, src_prefix)) {
            free(norm);
            continue;
        }
        const char *rel = norm + strlen(src_prefix);
        StrBuf name = {0}, source_path = {0};
        sb_puts(&source_path, "src/");
        const char *ext = path_ext(rel);
        for (const char *p = rel; *p; p++) {
            char ch = *p == '\\' ? '/' : *p;
            if (p < ext) sb_putc(&name, ch);
            sb_putc(&source_path, ch);
        }
        size_t cat = COUNTOF(CATEGORIES);
        for (size_t k = 0; k < COUNTOF(CATEGORIES) && cat == COUNTOF(CATEGORIES); k++) {
            if (str_prefix(sb_cstr(&name), CATEGORIES[k].prefix)) cat = k;
        }
        Measures m = {0};
        m.total_units = 1;
        Json *funcs = json_array();
        bool all = true;
        for (size_t i = 0; i < t->nfuncs; i++) {
            const PdbFunc *f = &t->funcs[i];
            if (f->mod != pm->mod || (f->kind != PDB_GPROC && f->kind != PDB_LPROC)) continue;
            u32 size = f->has_contrib ? f->contrib_size : f->size;
            bool matched = spliced_exact(g, f->va);
            const u64 *best = umap_get(&g->func_fuzzy, f->va);
            u64 sim = best ? (*best >= 10000 ? 9999 : *best) : 0;
            double fuzzy = matched ? 100.0 : (double)sim / 100.0;
            m.total_code += size;
            m.total_functions++;
            m.fuzzy_weighted += fuzzy * size;
            if (matched) {
                m.matched_code += size;
                m.matched_functions++;
            } else {
                all = false;
            }
            Json *fj = json_push(funcs, json_object());
            json_set(fj, "name", json_str(*f->mangled ? f->mangled : f->name));
            json_set(fj, "size", json_u64str(size));
            json_set(fj, "fuzzy_match_percent", json_double(fuzzy));
            Json *meta = json_set(fj, "metadata", json_object());
            json_set(meta, "demangled_name", json_str(f->name));
            json_set(meta, "virtual_address", json_u64str(f->va));
            if (text && f->va >= c->pe.image_base + text->rva) {
                json_set(fj, "address", json_u64str(f->va - c->pe.image_base - text->rva));
            }
        }
        for (size_t i = 0; i < t->nglobals; i++) {
            const PdbGlobal *gl = &t->globals[i];
            if (!global_of_module(gl, pm->mod) || !gl->has_size || pdbtab_func_containing(t, gl->va)) continue;
            m.total_data += gl->size;
            if (spliced_exact(g, gl->va)) {
                m.matched_data += gl->size;
            } else {
                all = false;
            }
        }
        for (size_t i = 0; i < vts.len; i++) {
            if (vts.data[i].mod != pm->mod) continue;
            m.total_data += vts.data[i].size;
            if (spliced_exact(g, vts.data[i].va)) {
                m.matched_data += vts.data[i].size;
            } else {
                all = false;
            }
        }
        const ModState *ms = NULL;
        for (size_t i = 0; i < g->mods.len; i++) {
            if (g->mods.data[i].mod == pm->mod) ms = &g->mods.data[i];
        }
        bool complete = all && ms && ms->compiled && ms->clean;
        if (complete) {
            m.complete_code = m.total_code;
            m.complete_data = m.total_data;
            m.complete_units = 1;
        }
        Json *u = json_push(units, json_object());
        json_set(u, "name", json_str(sb_cstr(&name)));
        json_set(u, "measures", measures_json(&m));
        Json *sections = json_set(u, "sections", json_array());
        Json *st = json_push(sections, json_object());
        json_set(st, "name", json_str(".text"));
        json_set(st, "size", json_u64str(m.total_code));
        json_set(st, "fuzzy_match_percent",
                 json_double(m.total_code ? m.fuzzy_weighted / (double)m.total_code : 100.0));
        if (m.total_data) {
            Json *sd = json_push(sections, json_object());
            json_set(sd, "name", json_str(".data"));
            json_set(sd, "size", json_u64str(m.total_data));
            json_set(sd, "fuzzy_match_percent", json_double(percent(m.matched_data, m.total_data)));
        }
        json_set(u, "functions", funcs);
        Json *meta = json_set(u, "metadata", json_object());
        json_set(meta, "complete", json_bool(complete));
        json_set(meta, "source_path", json_str(sb_cstr(&source_path)));
        Json *pc = json_set(meta, "progress_categories", json_array());
        if (cat < COUNTOF(CATEGORIES)) {
            json_push(pc, json_str(CATEGORIES[cat].id));
            measures_add(&cats[cat], &m);
        }
        json_set(meta, "auto_generated", json_bool(false));
        measures_add(&total, &m);
        sb_free(&name);
        sb_free(&source_path);
        free(norm);
    }
    Json *report = json_object();
    json_set(report, "measures", measures_json(&total));
    json_set(report, "units", units);
    json_set(report, "version", json_uint(2));
    Json *categories = json_set(report, "categories", json_array());
    for (size_t k = 0; k < COUNTOF(CATEGORIES); k++) {
        Json *cj = json_push(categories, json_object());
        json_set(cj, "id", json_str(CATEGORIES[k].id));
        json_set(cj, "name", json_str(CATEGORIES[k].name));
        json_set(cj, "measures", measures_json(&cats[k]));
    }
    StrBuf out = {0};
    json_write(report, &out, false);
    sb_putc(&out, '\n');
    char *dir = path_dirname(path);
    bool ok = fs_mkdirs(dir) && fs_write_atomic(path, out.data, out.len);
    free(dir);
    if (ok) {
        printf("report: %s: %u units, %u of %u functions (%.2f%% of the code), %.2f%% of the data, %u complete "
               "units\n",
               path, total.total_units, total.matched_functions, total.total_functions,
               percent(total.matched_code, total.total_code), percent(total.matched_data, total.total_data),
               total.complete_units);
    }
    sb_free(&out);
    json_free(report);
    vec_free(&vts);
    free(src_prefix);
    return ok;
}

/* ---- the end ---------------------------------------------------------------------------------------------------- */

int gate_finish(Gate *g, const char *report_path) {
    Ctx *c = g->c;
    u32 exact = 0;
    for (size_t i = 0; i < g->splices.len; i++) exact += g->splices.data[i].exact;
    printf("gate: %u unit%s: spliced %u function%s, %u global%s, %u vtable%s, %u .rtc section%s (%u bytes); %u of %zu "
           "exact\n",
           g->nunits, g->nunits == 1 ? "" : "s", g->funcs, g->funcs == 1 ? "" : "s", g->globals,
           g->globals == 1 ? "" : "s", g->vtables, g->vtables == 1 ? "" : "s", g->rtcs, g->rtcs == 1 ? "" : "s",
           g->bytes, exact, g->splices.len);
    char *dir = path_join(c->build_dir, "gate");
    char *copy = path_join(dir, path_basename(c->pe.path));
    bool written = fs_mkdirs(dir) && fs_write_atomic(copy, g->image, g->size);
    if (!written) vec_push(&g->failures, xprintf("writing %s: %s", copy, err_msg()));
    check_hashes(g, copy);
    if (g->have_rules) {
        printf("gate: rules: %u files, %u errors, %u warnings; %u claimed function%s refused\n", g->rules.files,
               g->rules.errors, g->rules.warnings, g->rule_refused, g->rule_refused == 1 ? "" : "s");
        for (size_t i = 0; i < g->rules.notes.len; i++) printf("gate: rules: %s\n", g->rules.notes.data[i]);
        /* the errors outside a function's body (types, globals, annotations) fail the gate as well */
        for (size_t i = 0; i < g->rules.findings.len; i++) {
            const RulesFinding *fd = &g->rules.findings.data[i];
            if (fd->severity != RULES_ERROR || fd->func_va) continue;
            vec_push(&g->failures,
                     xprintf("%s:%u: %s %s: %s", fd->file, fd->line, rules_severity_name(fd->severity), fd->rule,
                             fd->message));
        }
        rules_result_free(&g->rules);
    }
    int rc = 0;
    for (size_t i = 0; i < g->failures.len; i++) printf("GATE     %s\n", g->failures.data[i]);
    if (g->failures.len) {
        printf("gate: FAIL (%zu problem%s)\n", g->failures.len, g->failures.len == 1 ? "" : "s");
        rc = 1;
    } else {
        printf("gate: PASS\n");
    }
    if (report_path && !write_report(g, report_path)) {
        fprintf(stderr, "match: the report: %s\n", err_msg());
        rc = 2;
    }
    free(copy);
    free(dir);
    for (size_t i = 0; i < g->splices.len; i++) free(g->splices.data[i].name);
    vec_free(&g->splices);
    umap_free(&g->spliced);
    umap_free(&g->func_fuzzy);
    vec_free(&g->mods);
    strlist_free(&g->failures);
    free(g->image);
    free(g);
    return rc;
}
