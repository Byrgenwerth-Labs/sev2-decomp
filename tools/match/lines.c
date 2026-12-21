/* lines.c: COFF .debug$S C13 line-table extraction and comparison against PDB lines.tsv (docs/match.md). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"

static u16 rd16(const u8 *p) { return (u16)((u16)p[0] | (u16)p[1] << 8); }
static u32 rd32(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }

/* ---- COFF .debug$S C13 DEBUG_S_LINES extraction --------------------------------------------------------------- */

typedef struct {
    int secno;  /* 1-based code section */
    u32 offset; /* offset within that code section */
    u32 line;
    u32 order;
    u32 fileid; /* the line block's file: an offset into the object's DEBUG_S_FILECHKSMS */
} ObjLineEntry;

typedef struct {
    ObjLineEntry *entries;
    size_t count;
    const u8 *chksms, *strtab; /* DEBUG_S_FILECHKSMS (0xF4) and DEBUG_S_STRINGTABLE (0xF3), when found */
    u32 nchksms, nstrtab;
} ObjLineTable;

static int cmp_obj_line(const void *a, const void *b) {
    const ObjLineEntry *x = a, *y = b;
    if (x->secno != y->secno) return x->secno < y->secno ? -1 : 1;
    if (x->offset != y->offset) return x->offset < y->offset ? -1 : 1;
    return x->order < y->order ? -1 : x->order > y->order ? 1 : 0;
}

static bool resolve_lines_target(const Coff *obj, int ds_secno, const CoffSection *ds, u32 sub_off, u32 stored_off,
                                 int *sec_out, u32 *base_off_out) {
    int target_sec = 0;
    u32 base_off = stored_off;
    bool found_reloc = false;
    for (u16 r = 0; r < ds->nrelocs; r++) {
        const CoffReloc *rel = &ds->relocs[r];
        if (rel->offset == sub_off && rel->type == COFF_REL_I386_SECREL) {
            const CoffSymbol *sym = coff_symbol(obj, rel->symbol);
            if (sym && sym->section > 0) {
                target_sec = sym->section;
                base_off = sym->value + stored_off;
                found_reloc = true;
                break;
            }
        }
    }
    if (!found_reloc) {
        for (u16 r = 0; r < ds->nrelocs; r++) {
            const CoffReloc *rel = &ds->relocs[r];
            if (rel->offset == sub_off + 4 && rel->type == COFF_REL_I386_SECTION) {
                const CoffSymbol *sym = coff_symbol(obj, rel->symbol);
                if (sym && sym->section > 0) {
                    target_sec = sym->section;
                    base_off = sym->value + stored_off;
                    found_reloc = true;
                    break;
                }
            }
        }
    }
    if (!found_reloc) {
        u8 sel = 0;
        int assoc = 0;
        if (rtc_section_comdat(obj, ds_secno, &sel, &assoc) && sel == COFF_COMDAT_ASSOCIATIVE && assoc > 0) {
            target_sec = assoc;
            base_off = stored_off;
            found_reloc = true;
        }
    }
    if (!found_reloc || target_sec <= 0 || target_sec > obj->nsections) return false;
    *sec_out = target_sec;
    *base_off_out = base_off;
    return true;
}

static void obj_lines_build(const Coff *obj, ObjLineTable *out) {
    memset(out, 0, sizeof *out);
    VEC(ObjLineEntry) list = {0};
    for (u16 si = 0; si < obj->nsections; si++) {
        const CoffSection *ds = &obj->sections[si];
        if (!ds->name || strcmp(ds->name, ".debug$S") != 0) continue;
        if (!ds->data || ds->raw_size < 4 || rd32(ds->data) != 4u) continue;
        u32 pos = 4;
        while (pos + 8 <= ds->raw_size) {
            u32 sub_type = rd32(ds->data + pos);
            u32 sub_len = rd32(ds->data + pos + 4);
            if (sub_len > ds->raw_size - pos - 8) break;
            u32 sub_off = pos + 8;
            u32 step = 8u + ((sub_len + 3u) & ~3u);
            pos = step <= ds->raw_size - pos ? pos + step : ds->raw_size;
            if (sub_type & 0x80000000u) continue; /* DEBUG_S_IGNORE */
            if (sub_type == 0xF4u && !out->chksms) {
                out->chksms = ds->data + sub_off;
                out->nchksms = sub_len;
            } else if (sub_type == 0xF3u && !out->strtab) {
                out->strtab = ds->data + sub_off;
                out->nstrtab = sub_len;
            }
            if (sub_type != 0xF2u || sub_len < 12) continue; /* DEBUG_S_LINES */

            const u8 *sub = ds->data + sub_off;
            u32 off_con = rd32(sub);
            u16 flags = rd16(sub + 6);
            int target_sec = 0;
            u32 base_off = 0;
            if (!resolve_lines_target(obj, (int)(si + 1), ds, sub_off, off_con, &target_sec, &base_off)) continue;

            u32 bpos = 12;
            while (bpos + 12 <= sub_len) {
                u32 n = rd32(sub + bpos + 4);
                u32 cb = rd32(sub + bpos + 8);
                u32 max_n = (sub_len - bpos - 12) / 8u;
                if (n > max_n) break;
                u32 need = 12u + n * 8u + ((flags & 1u) ? n * 4u : 0u);
                if (cb < need || cb > sub_len - bpos) break;
                u32 fileid = rd32(sub + bpos);
                for (u32 k = 0; k < n; k++) {
                    u32 e_off = rd32(sub + bpos + 12 + k * 8);
                    u32 bits = rd32(sub + bpos + 12 + k * 8 + 4);
                    u32 line = bits & 0xFFFFFFu;
                    ObjLineEntry e = {target_sec, base_off + e_off, line, (u32)list.len, fileid};
                    vec_push(&list, e);
                }
                bpos += cb;
            }
        }
    }
    if (list.len > 1) qsort(list.data, list.len, sizeof *list.data, cmp_obj_line);
    out->entries = list.data;
    out->count = list.len;
}

static void obj_lines_free(ObjLineTable *t) {
    free(t->entries);
    memset(t, 0, sizeof *t);
}

static void obj_lines_query(const ObjLineTable *t, int secno, u32 sec_offset, u32 length, CodeLine **out,
                            size_t *nout) {
    *out = NULL;
    *nout = 0;
    if (!t->count || secno <= 0 || !length) return;
    /* Lower bound on (secno, sec_offset). */
    size_t lo = 0, hi = t->count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        const ObjLineEntry *e = &t->entries[mid];
        if (e->secno < secno || (e->secno == secno && e->offset < sec_offset)) lo = mid + 1;
        else hi = mid;
    }
    VEC(CodeLine) list = {0};
    for (size_t i = lo; i < t->count; i++) {
        const ObjLineEntry *e = &t->entries[i];
        if (e->secno != secno || e->offset >= sec_offset + length) break;
        CodeLine cl = {e->offset - sec_offset, e->line};
        vec_push(&list, cl);
    }
    *out = list.data;
    *nout = list.len;
}

void obj_extract_lines(const Coff *obj, int secno, u32 sec_offset, u32 length, CodeLine **out, size_t *nout) {
    ObjLineTable tbl;
    obj_lines_build(obj, &tbl);
    obj_lines_query(&tbl, secno, sec_offset, length, out, nout);
    obj_lines_free(&tbl);
}

struct ObjLines {
    ObjLineTable t;
};

ObjLines *obj_lines_open(const Coff *obj) {
    ObjLines *l = xcalloc(1, sizeof *l);
    obj_lines_build(obj, &l->t);
    return l;
}

void obj_lines_close(ObjLines *l) {
    if (!l) return;
    obj_lines_free(&l->t);
    free(l);
}

/* The name of a line block's file: its DEBUG_S_FILECHKSMS entry gives a DEBUG_S_STRINGTABLE offset. */
static char *obj_file_name(const ObjLineTable *t, u32 fileid) {
    if (!t->chksms || !t->strtab || fileid > t->nchksms || t->nchksms - fileid < 6) return NULL;
    u32 name_off = rd32(t->chksms + fileid);
    if (name_off >= t->nstrtab) return NULL;
    const char *s = (const char *)t->strtab + name_off;
    size_t n = 0;
    while (name_off + n < t->nstrtab && s[n]) n++;
    if (name_off + n >= t->nstrtab || !n) return NULL;
    return xstrndup(s, n);
}

bool obj_lines_first(const ObjLines *l, int secno, u32 sec_offset, u32 length, char **file_out, u32 *line_out) {
    const ObjLineTable *t = &l->t;
    *file_out = NULL;
    *line_out = 0;
    if (!t->count || secno <= 0 || !length) return false;
    size_t lo = 0, hi = t->count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        const ObjLineEntry *e = &t->entries[mid];
        if (e->secno < secno || (e->secno == secno && e->offset < sec_offset)) lo = mid + 1;
        else hi = mid;
    }
    if (lo >= t->count) return false;
    const ObjLineEntry *e = &t->entries[lo];
    if (e->secno != secno || e->offset >= sec_offset + length) return false;
    *file_out = obj_file_name(t, e->fileid);
    *line_out = e->line;
    return *file_out != NULL;
}

/* ---- line-table comparison ------------------------------------------------------------------------------------ */

static void pdb_lines_for_func(Ctx *c, u32 func_va, CodeLine **out, size_t *nout) {
    *out = NULL;
    *nout = 0;
    const u64 *first = umap_get(&c->pdb_lines_first, func_va);
    const u64 *cnt = umap_get(&c->pdb_lines_count, func_va);
    if (!first || !cnt || !*cnt) return;
    size_t n = (size_t)*cnt;
    CodeLine *arr = xmalloc(n * sizeof *arr);
    for (size_t i = 0; i < n; i++) {
        const PdbLineRec *r = &c->pdb_lines[(size_t)*first + i];
        arr[i] = (CodeLine){r->offset, r->line};
    }
    *out = arr;
    *nout = n;
}

void compare_func_line_entries(const CodeLine *ours, size_t nours, const CodeLine *target, size_t ntarget,
                               LineDiffEntry **diffs_out, size_t *ndiffs_out, FuncLines *summary_out) {
    memset(summary_out, 0, sizeof *summary_out);
    summary_out->checked = true;
    summary_out->nours = (u32)nours;
    summary_out->ntarget = (u32)ntarget;
    summary_out->has_entries = (nours > 0 || ntarget > 0);

    VEC(LineDiffEntry) diffs = {0};
    bool have_first_extra = false, have_first_missing = false, have_first_shifted = false;
    LineDiffEntry first_extra = {0}, first_missing = {0}, first_shifted = {0};

    size_t i = 0, j = 0;
    while (i < nours || j < ntarget) {
        if (i < nours && j < ntarget && ours[i].offset == target[j].offset) {
            u32 off = ours[i].offset;
            size_t i2 = i + 1;
            while (i2 < nours && ours[i2].offset == off) i2++;
            size_t j2 = j + 1;
            while (j2 < ntarget && target[j2].offset == off) j2++;
            size_t na = i2 - i, nb = j2 - j;
            if (na == 1 && nb == 1) {
                LineDiffEntry e;
                e.offset = off;
                e.ours_line = ours[i].line;
                e.target_line = target[j].line;
                if (ours[i].line == target[j].line) {
                    e.kind = LINE_EXACT;
                } else {
                    e.kind = LINE_SHIFTED;
                    summary_out->shifted++;
                    if (!have_first_shifted) {
                        first_shifted = e;
                        have_first_shifted = true;
                    }
                }
                if (diffs_out) vec_push(&diffs, e);
            } else {
                u8 *used_a = xcalloc(na, 1);
                u8 *used_b = xcalloc(nb, 1);
                /* 1. Exact matches at this offset first. */
                for (size_t a = 0; a < na; a++) {
                    for (size_t b = 0; b < nb; b++) {
                        if (used_b[b]) continue;
                        if (ours[i + a].line == target[j + b].line) {
                            used_a[a] = used_b[b] = 1;
                            LineDiffEntry e = {LINE_EXACT, off, ours[i + a].line, target[j + b].line};
                            if (diffs_out) vec_push(&diffs, e);
                            break;
                        }
                    }
                }
                /* 2. Pair remaining same-offset entries as LINE_SHIFTED. */
                size_t b = 0;
                for (size_t a = 0; a < na; a++) {
                    if (used_a[a]) continue;
                    while (b < nb && used_b[b]) b++;
                    if (b < nb) {
                        used_a[a] = used_b[b] = 1;
                        LineDiffEntry e = {LINE_SHIFTED, off, ours[i + a].line, target[j + b].line};
                        summary_out->shifted++;
                        if (!have_first_shifted) {
                            first_shifted = e;
                            have_first_shifted = true;
                        }
                        if (diffs_out) vec_push(&diffs, e);
                        b++;
                    }
                }
                /* 3. Leftover extras / missings at this offset. */
                for (size_t a = 0; a < na; a++) {
                    if (used_a[a]) continue;
                    LineDiffEntry e = {LINE_EXTRA, off, ours[i + a].line, 0};
                    summary_out->extra++;
                    if (!have_first_extra) {
                        first_extra = e;
                        have_first_extra = true;
                    }
                    if (diffs_out) vec_push(&diffs, e);
                }
                for (size_t bb = 0; bb < nb; bb++) {
                    if (used_b[bb]) continue;
                    LineDiffEntry e = {LINE_MISSING, off, 0, target[j + bb].line};
                    summary_out->missing++;
                    if (!have_first_missing) {
                        first_missing = e;
                        have_first_missing = true;
                    }
                    if (diffs_out) vec_push(&diffs, e);
                }
                free(used_a);
                free(used_b);
            }
            i = i2;
            j = j2;
        } else if (j == ntarget || (i < nours && ours[i].offset < target[j].offset)) {
            LineDiffEntry e = {LINE_EXTRA, ours[i].offset, ours[i].line, 0};
            summary_out->extra++;
            if (!have_first_extra) {
                first_extra = e;
                have_first_extra = true;
            }
            if (diffs_out) vec_push(&diffs, e);
            i++;
        } else {
            LineDiffEntry e = {LINE_MISSING, target[j].offset, 0, target[j].line};
            summary_out->missing++;
            if (!have_first_missing) {
                first_missing = e;
                have_first_missing = true;
            }
            if (diffs_out) vec_push(&diffs, e);
            j++;
        }
    }

    if (summary_out->has_entries) {
        if (!summary_out->extra && !summary_out->missing && !summary_out->shifted) {
            summary_out->exact = true;
            summary_out->summary = xstrdup("exact");
        } else {
            StrBuf sb = {0};
            if (summary_out->extra) {
                sb_printf(&sb, "%u extra (+0x%04X L%u%s)", summary_out->extra, first_extra.offset,
                          first_extra.ours_line, summary_out->extra > 1 ? ", ..." : "");
            }
            if (summary_out->missing) {
                if (sb.len) sb_puts(&sb, ", ");
                sb_printf(&sb, "%u missing (+0x%04X L%u%s)", summary_out->missing, first_missing.offset,
                          first_missing.target_line, summary_out->missing > 1 ? ", ..." : "");
            }
            if (summary_out->shifted) {
                if (sb.len) sb_puts(&sb, ", ");
                sb_printf(&sb, "%u shifted (+0x%04X L%u vs L%u%s)", summary_out->shifted, first_shifted.offset,
                          first_shifted.ours_line, first_shifted.target_line, summary_out->shifted > 1 ? ", ..." : "");
            }
            summary_out->summary = sb_detach(&sb);
        }
    }

    if (diffs_out) {
        *diffs_out = diffs.data;
        if (ndiffs_out) *ndiffs_out = diffs.len;
    } else {
        vec_free(&diffs);
    }
}

void compare_unit_lines(Ctx *c, const Coff *obj, UnitResult *r) {
    ctx_load_pdb_lines(c);
    if (!c->have_pdb_lines) return;
    ObjLineTable tbl;
    obj_lines_build(obj, &tbl);
    for (size_t i = 0; i < r->nfuncs; i++) {
        FuncResult *f = &r->funcs[i];
        if (!f->pdb || !f->section || f->status == ST_MISSING || f->status == ST_EXTRA) continue;
        CodeLine *ours = NULL, *target = NULL;
        size_t nours = 0, ntarget = 0;
        obj_lines_query(&tbl, f->section, f->sec_offset, f->length, &ours, &nours);
        pdb_lines_for_func(c, f->va, &target, &ntarget);
        free(f->lines.summary);
        compare_func_line_entries(ours, nours, target, ntarget, NULL, NULL, &f->lines);
        free(ours);
        free(target);
    }
    obj_lines_free(&tbl);
}

/* ---- --lines listing ------------------------------------------------------------------------------------------ */

bool view_unit_lines(Ctx *c, const Unit *u, const Coff *obj, const UnitResult *r, bool summary_only, bool verbose,
                     FILE *out) {
    ctx_load_pdb_lines(c);
    if (!c->have_pdb_lines) return err_set("lines.tsv not found in %s (run pdbx.exe extract)", c->tabs.dir);
    ObjLineTable tbl;
    obj_lines_build(obj, &tbl);

    fprintf(out, "%s  %s  mod %d\n", u->rel, u->mod->object, u->mod->mod);
    u32 own_total = 0, own_exact = 0, own_struct = 0, own_place = 0;
    u32 sh_total = 0, sh_exact = 0, sh_struct = 0, sh_place = 0;

    for (size_t i = 0; i < r->nfuncs; i++) {
        const FuncResult *f = &r->funcs[i];
        if (!f->pdb || !f->section || f->status == ST_MISSING || f->status == ST_EXTRA) continue;

        CodeLine *ours = NULL, *target = NULL;
        size_t nours = 0, ntarget = 0;
        obj_lines_query(&tbl, f->section, f->sec_offset, f->length, &ours, &nours);
        pdb_lines_for_func(c, f->va, &target, &ntarget);
        LineDiffEntry *diffs = NULL;
        size_t ndiffs = 0;
        FuncLines fl;
        compare_func_line_entries(ours, nours, target, ntarget, &diffs, &ndiffs, &fl);

        if (fl.has_entries) {
            if (f->shared) {
                sh_total++;
                if (fl.exact) sh_exact++;
                else if (fl.extra || fl.missing) sh_struct++;
                else sh_place++;
            } else {
                own_total++;
                if (fl.exact) own_exact++;
                else if (fl.extra || fl.missing) own_struct++;
                else own_place++;
            }
        }

        if (!summary_only || (fl.has_entries && !fl.exact)) {
            const char *st = f->instance ? "INSTANCE" : f->shared ? "SHARED" : status_name(f->status);
            if (!fl.has_entries) {
                if (!f->shared || verbose) {
                    fprintf(out, "%-8s 0x%08X  %s  (no line entries)\n", st, f->va, f->name);
                }
            } else if (fl.exact) {
                fprintf(out, "%-8s 0x%08X  %s  lines: exact (%u entr%s)\n", st, f->va, f->name, fl.nours,
                        fl.nours == 1 ? "y" : "ies");
                if (!f->shared || verbose) {
                    for (size_t k = 0; k < ndiffs; k++) {
                        fprintf(out, "    +0x%04X  L%-6u | +0x%04X  L%u\n", diffs[k].offset, diffs[k].ours_line,
                                diffs[k].offset, diffs[k].target_line);
                    }
                }
            } else {
                fprintf(out, "%-8s 0x%08X  %s  lines: %s  (ours %u, target %u)\n", st, f->va, f->name,
                        fl.summary ? fl.summary : "", fl.nours, fl.ntarget);
                for (size_t k = 0; k < ndiffs; k++) {
                    const LineDiffEntry *e = &diffs[k];
                    if (e->kind == LINE_EXACT) {
                        fprintf(out, "    +0x%04X  L%-6u | +0x%04X  L%u\n", e->offset, e->ours_line, e->offset,
                                e->target_line);
                    } else if (e->kind == LINE_SHIFTED) {
                        i32 delta = (i32)e->ours_line - (i32)e->target_line;
                        fprintf(out, "  * +0x%04X  L%-6u | +0x%04X  L%-6u  (delta %+d, placement)\n", e->offset,
                                e->ours_line, e->offset, e->target_line, delta);
                    } else if (e->kind == LINE_EXTRA) {
                        fprintf(out, "  + +0x%04X  L%-6u |                  (only in ours, structural)\n", e->offset,
                                e->ours_line);
                    } else {
                        fprintf(out, "  -                 | +0x%04X  L%-6u  (only in target, structural)\n", e->offset,
                                e->target_line);
                    }
                }
            }
        }

        free(fl.summary);
        free(diffs);
        free(ours);
        free(target);
    }

    fprintf(out, "lines: %u/%u own functions exact", own_exact, own_total);
    if (own_exact < own_total) {
        fprintf(out, " (%u structural, %u placement)", own_struct, own_place);
    }
    if (sh_total) {
        fprintf(out, "; %u/%u shared exact", sh_exact, sh_total);
        if (sh_exact < sh_total) fprintf(out, " (%u structural, %u placement)", sh_struct, sh_place);
    }
    fprintf(out, "\n");

    obj_lines_free(&tbl);
    return true;
}
