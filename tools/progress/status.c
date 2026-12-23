/* Status page and progress map generator (status.h). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sev2/json.h"
#include "sev2/map.h"
#include "status.h"

#define COL_BG "#0d1117"
#define COL_DONE "#2ea043"
#define COL_PROG "#a4a61d"
#define COL_ORIG "#59636e"
#define COL_HATCH "#3d444d"
#define COL_TEXT "#f0f6fc"
#define COL_MUTED "#9198a1"
#define COL_BADGE "#1f6feb"

#define CELL_PX 2
#define LEFT_COLS 200
#define LEFT_W (CELL_PX * LEFT_COLS) /* 400 */
#define MARGIN 12
#define PANEL_GAP 18
#define RIGHT_X (MARGIN + LEFT_W + PANEL_GAP) /* 430 */
#define RIGHT_W 758
#define SVG_W (RIGHT_X + RIGHT_W + MARGIN) /* 1200 */
#define TOP_Y 66
#define COL_GAP 6
#define COL_HEADER 32
#define MIN_MAP_H 220
#define MIN_COL_W 42.0

#define MARKER_BEGIN "<!-- status:begin -->"
#define MARKER_END "<!-- status:end -->"

/* ---- JSON parsing helpers -------------------------------------------------------------------------------------- */

static bool json_read_u64(const Json *obj, const char *key, u64 *out) {
    const Json *v = json_get(obj, key);
    if (!v) return false;
    if (v->type == JSON_STRING) return str_parse_u64(v->str.s, out);
    return json_as_u64(v, out);
}

static bool json_read_u32(const Json *obj, const char *key, u32 *out) {
    u64 v = 0;
    if (!json_read_u64(obj, key, &v) || v > UINT32_MAX) return false;
    *out = (u32)v;
    return true;
}

static bool json_read_double(const Json *obj, const char *key, double *out) {
    const Json *v = json_get(obj, key);
    if (!v) return false;
    if (v->type == JSON_DOUBLE) {
        *out = v->d;
        return true;
    }
    if (v->type == JSON_INT) {
        *out = (double)v->i;
        return true;
    }
    if (v->type == JSON_UINT) {
        *out = (double)v->u;
        return true;
    }
    return false;
}

static void read_measures(const Json *obj, StatusMeasures *m) {
    if (!obj || obj->type != JSON_OBJECT) return;
    json_read_u64(obj, "total_code", &m->total_code);
    json_read_u64(obj, "matched_code", &m->matched_code);
    json_read_u64(obj, "total_data", &m->total_data);
    json_read_u64(obj, "matched_data", &m->matched_data);
    json_read_u64(obj, "complete_code", &m->complete_code);
    json_read_u64(obj, "complete_data", &m->complete_data);
    json_read_u32(obj, "total_functions", &m->total_functions);
    json_read_u32(obj, "matched_functions", &m->matched_functions);
    json_read_u32(obj, "total_units", &m->total_units);
    json_read_u32(obj, "complete_units", &m->complete_units);
    json_read_double(obj, "fuzzy_match_percent", &m->fuzzy_match_percent);
}

static int cmp_func_va(const void *a, const void *b) {
    const StatusFunc *fa = (const StatusFunc *)a;
    const StatusFunc *fb = (const StatusFunc *)b;
    if (fa->va < fb->va) return -1;
    if (fa->va > fb->va) return 1;
    if (fa->order < fb->order) return -1;
    if (fa->order > fb->order) return 1;
    return 0;
}

static const char *unit_short_name(const char *name) {
    const char *slash = strrchr(name, '/');
    return slash && slash[1] ? slash + 1 : name;
}

bool status_parse_report(const char *source, const u8 *data, size_t size, StatusReport *out) {
    memset(out, 0, sizeof *out);
    if (size == 0) return err_set("%s: the report is empty", source);
    if (data[0] != '{')
        return err_set("%s: the report does not start with '{' (objdiff would read it as protobuf, not JSON)", source);
    Json *root = json_parse((const char *)data, size, source);
    if (!root) return false;

    u64 version = 0;
    if (!json_get_u64(root, "version", &version)) {
        json_free(root);
        return err_set("%s: the report has no top-level \"version\"", source);
    }
    if (version != 2) {
        json_free(root);
        return err_set("%s: the report is version %llu, expected 2", source, (unsigned long long)version);
    }

    StrMap cat_index = {0};
    VEC(bool) cat_has_measures = {0};
    const Json *cats = json_get(root, "categories");
    if (cats && cats->type == JSON_ARRAY) {
        for (size_t i = 0; i < json_len(cats); i++) {
            const Json *cj = json_at(cats, i);
            const char *id = json_get_str(cj, "id");
            const char *name = json_get_str(cj, "name");
            if (!id || !*id) continue;
            bool ins = false;
            u64 *slot = smap_put(&cat_index, id, &ins);
            if (!ins) continue;
            *slot = out->categories.len;
            StatusCategory *c = vec_push_zero(&out->categories);
            c->id = xstrdup(id);
            c->name = xstrdup(name && *name ? name : id);
            const Json *cm = json_get(cj, "measures");
            bool has_m = cm && cm->type == JSON_OBJECT;
            vec_push(&cat_has_measures, has_m);
            if (has_m) read_measures(cm, &c->m);
        }
    }

    const Json *units = json_get(root, "units");
    if (!units || units->type != JSON_ARRAY) {
        smap_free(&cat_index);
        vec_free(&cat_has_measures);
        status_report_free(out);
        json_free(root);
        return err_set("%s: the report has no \"units\" array", source);
    }

    StatusMeasures derived_total = {0};
    u32 func_order = 0;
    for (size_t ui = 0; ui < json_len(units); ui++) {
        const Json *uj = json_at(units, ui);
        const char *uname = json_get_str(uj, "name");
        if (!uname) uname = "";
        const Json *umeta = json_get(uj, "metadata");
        bool complete = false;
        if (umeta) json_get_bool(umeta, "complete", &complete);

        const char *cat_id = "other";
        const Json *pc = umeta ? json_get(umeta, "progress_categories") : NULL;
        if (pc && pc->type == JSON_ARRAY && json_len(pc) > 0) {
            const Json *c0 = json_at(pc, 0);
            if (c0 && c0->type == JSON_STRING && c0->str.s[0]) cat_id = c0->str.s;
        }
        size_t ci = SIZE_MAX;
        {
            bool ins = false;
            u64 *slot = smap_put(&cat_index, cat_id, &ins);
            if (ins) {
                *slot = out->categories.len;
                StatusCategory *c = vec_push_zero(&out->categories);
                c->id = xstrdup(cat_id);
                c->name = xstrdup(cat_id);
                vec_push(&cat_has_measures, false);
            }
            ci = (size_t)*slot;
        }

        StatusUnit *u = vec_push_zero(&out->units);
        u->name = xstrdup(uname);
        u->short_name = xstrdup(unit_short_name(uname));
        u->category = xstrdup(cat_id);
        u->complete = complete;

        StatusMeasures um = {0};
        const Json *um_json = json_get(uj, "measures");
        bool has_um = um_json && um_json->type == JSON_OBJECT;
        if (has_um) read_measures(um_json, &um);

        const Json *funcs = json_get(uj, "functions");
        u64 u_code = 0, u_mcode = 0;
        if (funcs && funcs->type == JSON_ARRAY) {
            for (size_t fi = 0; fi < json_len(funcs); fi++) {
                const Json *fj = json_at(funcs, fi);
                u64 va = 0, fsize = 0;
                double fuzzy = 0.0;
                const Json *fmeta = json_get(fj, "metadata");
                if (!fmeta || !json_read_u64(fmeta, "virtual_address", &va)) json_read_u64(fj, "address", &va);
                json_read_u64(fj, "size", &fsize);
                json_read_double(fj, "fuzzy_match_percent", &fuzzy);

                StatusFuncState st = STATUS_FUNC_ORIGINAL;
                if (fuzzy >= 100.0) st = STATUS_FUNC_MATCHED;
                else if (fuzzy > 0.0) st = STATUS_FUNC_PROGRESS;

                StatusFunc sf = {.va = va, .size = fsize, .order = func_order++, .state = st};
                vec_push(&out->funcs, sf);

                u->total++;
                u_code += fsize;
                if (st == STATUS_FUNC_MATCHED) {
                    u->matched++;
                    u_mcode += fsize;
                } else if (st == STATUS_FUNC_PROGRESS) {
                    u->in_progress++;
                }
            }
        }

        derived_total.total_units++;
        if (complete) derived_total.complete_units++;
        derived_total.total_functions += u->total;
        derived_total.matched_functions += u->matched;
        derived_total.in_progress_functions += u->in_progress;
        derived_total.total_code += has_um ? um.total_code : u_code;
        derived_total.matched_code += has_um ? um.matched_code : u_mcode;
        derived_total.total_data += um.total_data;
        derived_total.matched_data += um.matched_data;

        if (ci != SIZE_MAX) {
            StatusCategory *c = &out->categories.data[ci];
            c->m.in_progress_functions += u->in_progress;
            if (!cat_has_measures.data[ci]) {
                c->m.total_units++;
                if (complete) c->m.complete_units++;
                c->m.total_functions += u->total;
                c->m.matched_functions += u->matched;
                c->m.total_code += has_um ? um.total_code : u_code;
                c->m.matched_code += has_um ? um.matched_code : u_mcode;
                c->m.total_data += um.total_data;
                c->m.matched_data += um.matched_data;
            }
        }
    }

    const Json *tm = json_get(root, "measures");
    if (tm && tm->type == JSON_OBJECT) {
        read_measures(tm, &out->total);
        out->total.in_progress_functions = derived_total.in_progress_functions;
    } else {
        out->total = derived_total;
    }

    if (out->funcs.len > 1) qsort(out->funcs.data, out->funcs.len, sizeof(StatusFunc), cmp_func_va);

    smap_free(&cat_index);
    vec_free(&cat_has_measures);
    json_free(root);
    return true;
}

void status_report_free(StatusReport *r) {
    for (size_t i = 0; i < r->categories.len; i++) {
        free(r->categories.data[i].id);
        free(r->categories.data[i].name);
    }
    vec_free(&r->categories);
    for (size_t i = 0; i < r->units.len; i++) {
        free(r->units.data[i].name);
        free(r->units.data[i].short_name);
        free(r->units.data[i].category);
    }
    vec_free(&r->units);
    vec_free(&r->funcs);
    memset(r, 0, sizeof *r);
}

/* ---- text measurement and wrapping ----------------------------------------------------------------------------- */

static double char_em_width(u32 cp) {
    static const struct {
        const char *chars;
        double em;
    } table[] = {
        {"ijl|", 0.274},         {"f ", 0.352},        {".,;'", 0.364},      {"t", 0.394},         {"r", 0.427},
        {"/():-", 0.454},        {"csz", 0.525},       {"aekvxy", 0.600},    {"bdgpqhnuo", 0.623}, {"0123456789_", 0.636},
        {"w=", 0.818},           {"m", 0.973},         {"%", 1.076},
    };
    if (cp < 0x80) {
        for (size_t i = 0; i < COUNTOF(table); i++) {
            if (strchr(table[i].chars, (int)cp)) return table[i].em;
        }
    }
    return 0.8;
}

static u32 next_utf8(const char **p) {
    const u8 *s = (const u8 *)*p;
    u8 c = *s++;
    if (c < 0x80) {
        *p = (const char *)s;
        return c;
    }
    u32 cp = 0;
    int extra = 0;
    if ((c & 0xE0) == 0xC0) {
        cp = c & 0x1F;
        extra = 1;
    } else if ((c & 0xF0) == 0xE0) {
        cp = c & 0x0F;
        extra = 2;
    } else if ((c & 0xF8) == 0xF0) {
        cp = c & 0x07;
        extra = 3;
    } else {
        *p = (const char *)s;
        return 0xFFFD;
    }
    while (extra-- > 0 && (*s & 0xC0) == 0x80) cp = (cp << 6) | (*s++ & 0x3F);
    *p = (const char *)s;
    return cp;
}

double status_text_width(const char *text, int size, bool bold) {
    double sum = 0.0;
    const char *p = text;
    while (*p) sum += char_em_width(next_utf8(&p));
    return 1.05 * (double)size * (bold ? 1.12 : 1.0) * sum;
}

bool status_wrap_name(const char *name, int size, double max_width, StrList *lines) {
    strlist_free(lines);
    if (!name || !*name || max_width <= 0.0) return false;
    StrList parts = str_split(name, '_');
    bool ok = true;
    for (size_t i = 0; i < parts.len; i++) {
        char *piece = i + 1 < parts.len ? xprintf("%s_", parts.data[i]) : xstrdup(parts.data[i]);
        if (lines->len > 0) {
            char *joined = xprintf("%s%s", lines->data[lines->len - 1], piece);
            if (status_text_width(joined, size, true) <= max_width) {
                free(lines->data[lines->len - 1]);
                lines->data[lines->len - 1] = joined;
                free(piece);
                continue;
            }
            free(joined);
        }
        if (status_text_width(piece, size, true) <= max_width) {
            vec_push(lines, piece);
        } else {
            free(piece);
            ok = false;
            break;
        }
    }
    strlist_free(&parts);
    if (!ok) strlist_free(lines);
    return ok;
}

/* ---- squarified treemap ---------------------------------------------------------------------------------------- */

static int cmp_sq_desc(const void *a, const void *b) {
    const SquarifyItem *ia = (const SquarifyItem *)a;
    const SquarifyItem *ib = (const SquarifyItem *)b;
    if (ia->value > ib->value) return -1;
    if (ia->value < ib->value) return 1;
    if (ia->index < ib->index) return -1;
    if (ia->index > ib->index) return 1;
    return 0;
}

static double row_worst_aspect(const SquarifyItem *row, size_t n, double side, double scale) {
    u64 sum = 0;
    for (size_t i = 0; i < n; i++) sum += row[i].value;
    double area = (double)sum * scale;
    double area2 = area * area;
    double side2 = side * side;
    double worst = 0.0;
    for (size_t i = 0; i < n; i++) {
        double vs = (double)row[i].value * scale;
        double r1 = (side2 * vs) / area2;
        double r2 = area2 / (side2 * vs);
        double m = r1 > r2 ? r1 : r2;
        if (i == 0 || m > worst) worst = m;
    }
    return worst;
}

void status_squarify(const SquarifyItem *in, size_t count, double x, double y, double w, double h,
                     SquarifyRectVec *out) {
    out->len = 0;
    if (!count || w <= 0.0 || h <= 0.0) return;

    SquarifyItem *items = xmalloc(count * sizeof *items);
    size_t n = 0;
    u64 total = 0;
    for (size_t i = 0; i < count; i++) {
        if (in[i].value == 0) continue;
        items[n++] = in[i];
        total += in[i].value;
    }
    if (!n || !total) {
        free(items);
        return;
    }
    qsort(items, n, sizeof *items, cmp_sq_desc);

    double scale = (w * h) / (double)total;
    size_t first = 0;
    while (first < n) {
        double side = w < h ? w : h;
        if (side <= 0.0) break;
        size_t take = 1;
        while (first + take < n &&
               row_worst_aspect(items + first, take + 1, side, scale) <=
                   row_worst_aspect(items + first, take, side, scale)) {
            take++;
        }
        u64 rsum = 0;
        for (size_t i = 0; i < take; i++) rsum += items[first + i].value;
        double area = (double)rsum * scale;
        double thick = area / side;
        double offset = 0.0;
        for (size_t i = 0; i < take; i++) {
            double len = ((double)items[first + i].value * scale) / thick;
            SquarifyRect r;
            r.index = items[first + i].index;
            if (w >= h) {
                r.x = x;
                r.y = y + offset;
                r.w = thick;
                r.h = len;
            } else {
                r.x = x + offset;
                r.y = y;
                r.w = len;
                r.h = thick;
            }
            vec_push(out, r);
            offset += len;
        }
        if (w >= h) {
            x += thick;
            w -= thick;
        } else {
            y += thick;
            h -= thick;
        }
        first += take;
    }
    free(items);
}

/* ---- SVG helpers ----------------------------------------------------------------------------------------------- */

static double pct(u64 part, u64 total) { return total ? 100.0 * (double)part / (double)total : 0.0; }

static u64 bytes_to_kb(u64 bytes) { return (bytes + 512) / 1024; }

static void xml_escape(StrBuf *out, const char *s) {
    for (const char *p = s; *p; p++) {
        switch (*p) {
        case '&': sb_puts(out, "&amp;"); break;
        case '<': sb_puts(out, "&lt;"); break;
        case '>': sb_puts(out, "&gt;"); break;
        case '"': sb_puts(out, "&quot;"); break;
        default: sb_putc(out, *p); break;
        }
    }
}

static size_t utf8_codepoints(const char *s) {
    size_t n = 0;
    const char *p = s;
    while (*p) {
        next_utf8(&p);
        n++;
    }
    return n;
}

static int emit_badge(StrBuf *svg, int x, const char *label, const char *val, const char *color) {
    int left = 8 * (int)utf8_codepoints(label) + 14;
    int right = 8 * (int)utf8_codepoints(val) + 14;
    sb_printf(svg,
              "<g transform=\"translate(%d,10)\" font-size=\"12\"><rect width=\"%d\" height=\"22\" fill=\"#555\"/>"
              "<rect x=\"%d\" width=\"%d\" height=\"22\" fill=\"%s\"/>"
              "<text x=\"%d\" y=\"15\" text-anchor=\"middle\">",
              x, left, left, right, color, left / 2);
    xml_escape(svg, label);
    sb_printf(svg, "</text><text x=\"%d\" y=\"15\" text-anchor=\"middle\" class=\"b\">", left + right / 2);
    xml_escape(svg, val);
    sb_puts(svg, "</text></g>\n");
    return left + right;
}

static void emit_legend(StrBuf *svg, double x, int y) {
    static const char title[] = "Units by category, sized by functions:";
    sb_printf(svg, "<text x=\"%.1f\" y=\"%d\" font-size=\"13\">%s</text>\n", x, y + 10, title);
    x += status_text_width(title, 13, false) + 10.0;
    static const struct {
        const char *fill, *text;
    } keys[] = {
        {COL_DONE, "matched"},
        {COL_PROG, "in progress"},
        {COL_ORIG, "original"},
        {"url(#hatch)", "not started"},
    };
    for (size_t i = 0; i < COUNTOF(keys); i++) {
        sb_printf(svg, "<rect x=\"%.1f\" y=\"%d\" width=\"11\" height=\"11\" fill=\"%s\"/>\n", x, y, keys[i].fill);
        sb_printf(svg, "<text x=\"%.1f\" y=\"%d\" font-size=\"11\">%s</text>\n", x + 15.0, y + 10, keys[i].text);
        x += 15.0 + status_text_width(keys[i].text, 11, false) + 12.0;
    }
}

static void emit_label(StrBuf *svg, double x, double y, const char *text, int size, const char *cls) {
    sb_printf(svg, "<text x=\"%.1f\" y=\"%.1f\" font-size=\"%d\" class=\"%s\">", x, y, size, cls);
    xml_escape(svg, text);
    sb_puts(svg, "</text>\n");
}

/* ---- left grid with 2D run merging into compact <path> elements ------------------------------------------------ */

typedef struct {
    u32 x, y, w, h;
} CellRect;

typedef VEC(CellRect) CellRectVec;

static void emit_state_path(StrBuf *svg, const StatusReport *r, StatusFuncState target, const char *pat_id) {
    size_t nfuncs = r->funcs.len;
    if (!nfuncs) return;
    size_t rows = (nfuncs + LEFT_COLS - 1) / LEFT_COLS;

    CellRectVec active = {0}, next = {0}, done = {0};
    for (size_t row = 0; row < rows; row++) {
        size_t lo = row * LEFT_COLS;
        size_t hi = lo + LEFT_COLS;
        if (hi > nfuncs) hi = nfuncs;
        size_t len = hi - lo;

        next.len = 0;
        size_t ai = 0;
        size_t c = 0;
        while (c < len) {
            if (r->funcs.data[lo + c].state != target) {
                c++;
                continue;
            }
            size_t start = c;
            while (c < len && r->funcs.data[lo + c].state == target) c++;
            u32 rx = (u32)(start * CELL_PX);
            u32 rw = (u32)((c - start) * CELL_PX);
            u32 ry = (u32)(row * CELL_PX);

            while (ai < active.len && active.data[ai].x < rx) {
                vec_push(&done, active.data[ai]);
                ai++;
            }
            if (ai < active.len && active.data[ai].x == rx && active.data[ai].w == rw) {
                CellRect merged = active.data[ai++];
                merged.h += CELL_PX;
                vec_push(&next, merged);
            } else {
                CellRect fresh = {rx, ry, rw, CELL_PX};
                vec_push(&next, fresh);
            }
        }
        while (ai < active.len) {
            vec_push(&done, active.data[ai]);
            ai++;
        }
        /* swap active and next */
        CellRectVec tmp = active;
        active = next;
        next = tmp;
    }
    for (size_t i = 0; i < active.len; i++) vec_push(&done, active.data[i]);

    if (done.len > 0) {
        sb_printf(svg, "<path fill=\"url(#%s)\" d=\"", pat_id);
        size_t col = 26;
        for (size_t i = 0; i < done.len; i++) {
            char seg[64];
            int slen = snprintf(seg, sizeof seg, "M%u %uh%uv%uh-%uz", done.data[i].x, done.data[i].y, done.data[i].w,
                                done.data[i].h, done.data[i].w);
            if (col > 26 && col + (size_t)slen > 120) {
                sb_putc(svg, '\n');
                col = 0;
            }
            sb_append(svg, seg, (size_t)slen);
            col += (size_t)slen;
        }
        sb_puts(svg, "\"/>\n");
    }

    vec_free(&active);
    vec_free(&next);
    vec_free(&done);
}

/* ---- right treemap blocks -------------------------------------------------------------------------------------- */

typedef struct {
    const char *name;      /* display name */
    const char *full_name; /* full unit path or category name for tooltip */
    u32 total, done, doing;
    u32 unit_count; /* for unstarted aggregate block */
    bool is_unstarted;
} MapBlock;

static int cmp_block_name(const void *a, const void *b) {
    const MapBlock *ba = (const MapBlock *)a;
    const MapBlock *bb = (const MapBlock *)b;
    if (ba->is_unstarted != bb->is_unstarted) return ba->is_unstarted ? 1 : -1;
    int c = strcmp(ba->name, bb->name);
    if (c != 0) return c;
    return strcmp(ba->full_name, bb->full_name);
}

static void emit_block(StrBuf *svg, const MapBlock *blk, double x, double y, double w, double h) {
    double minwh = w < h ? w : h;
    double inset = minwh >= 3.0 ? 0.5 : 0.0;
    x += inset;
    y += inset;
    w = w - 2.0 * inset;
    h = h - 2.0 * inset;
    if (w < 0.3) w = 0.3;
    if (h < 0.3) h = 0.3;

    sb_puts(svg, "<g><title>");
    xml_escape(svg, blk->full_name);
    if (blk->is_unstarted) {
        sb_printf(svg, " (not started): %u function%s across %u unit%s</title>\n", blk->total,
                  blk->total == 1 ? "" : "s", blk->unit_count, blk->unit_count == 1 ? "" : "s");
    } else {
        sb_printf(svg, ": %u function%s, %u matched, %u in progress</title>\n", blk->total,
                  blk->total == 1 ? "" : "s", blk->done, blk->doing);
    }

    if (blk->is_unstarted) {
        sb_printf(svg, "<rect x=\"%.1f\" y=\"%.1f\" width=\"%.1f\" height=\"%.1f\" fill=\"url(#hatch)\"/>\n", x, y, w,
                  h);
    } else if (blk->done == blk->total) {
        sb_printf(svg, "<rect x=\"%.1f\" y=\"%.1f\" width=\"%.1f\" height=\"%.1f\" fill=\"%s\"/>\n", x, y, w, h,
                  COL_DONE);
    } else if (blk->done + blk->doing == blk->total) {
        sb_printf(svg, "<rect x=\"%.1f\" y=\"%.1f\" width=\"%.1f\" height=\"%.1f\" fill=\"%s\"/>\n", x, y, w, h,
                  COL_PROG);
        if (blk->done > 0) {
            double share = (double)blk->done / (double)blk->total;
            sb_printf(svg, "<rect x=\"%.1f\" y=\"%.1f\" width=\"%.1f\" height=\"%.1f\" fill=\"%s\"/>\n", x,
                      y + h * (1.0 - share), w, h * share, COL_DONE);
        }
    } else {
        sb_printf(svg, "<rect x=\"%.1f\" y=\"%.1f\" width=\"%.1f\" height=\"%.1f\" fill=\"%s\"/>\n", x, y, w, h,
                  COL_ORIG);
        if (blk->doing > 0) {
            double share = (double)(blk->done + blk->doing) / (double)blk->total;
            sb_printf(svg, "<rect x=\"%.1f\" y=\"%.1f\" width=\"%.1f\" height=\"%.1f\" fill=\"%s\"/>\n", x,
                      y + h * (1.0 - share), w, h * share, COL_PROG);
        }
        if (blk->done > 0) {
            double share = (double)blk->done / (double)blk->total;
            sb_printf(svg, "<rect x=\"%.1f\" y=\"%.1f\" width=\"%.1f\" height=\"%.1f\" fill=\"%s\"/>\n", x,
                      y + h * (1.0 - share), w, h * share, COL_DONE);
        }
    }

    static const int sizes[] = {11, 10, 9};
    for (size_t si = 0; si < COUNTOF(sizes); si++) {
        int sz = sizes[si];
        StrList lines = {0};
        if (status_wrap_name(blk->name, sz, w - 6.0, &lines) && lines.len > 0) {
            int step = sz + 2;
            if (h >= (double)(lines.len * (size_t)step + 4)) {
                const char *cls = blk->is_unstarted ? "lbl b i" : "lbl b";
                for (size_t li = 0; li < lines.len; li++) {
                    emit_label(svg, x + 3.0, y + 1.0 + (double)((li + 1) * (size_t)step) - 2.0, lines.data[li], sz,
                               cls);
                }
                char c0[64], c1[64];
                if (blk->is_unstarted) {
                    snprintf(c0, sizeof c0, "%u functions (%u units)", blk->total, blk->unit_count);
                    snprintf(c1, sizeof c1, "%u", blk->total);
                } else {
                    snprintf(c0, sizeof c0, "%u of %u matched", blk->done, blk->total);
                    snprintf(c1, sizeof c1, "%u/%u", blk->done, blk->total);
                }
                const char *counts[2] = {c0, c1};
                for (int k = 0; k < 2; k++) {
                    if (h >= (double)((lines.len + 1) * (size_t)step + 4) &&
                        status_text_width(counts[k], sz - 1, false) <= w - 6.0) {
                        emit_label(svg, x + 3.0, y + 1.0 + (double)((lines.len + 1) * (size_t)step) - 2.0, counts[k],
                                   sz - 1, "lbl");
                        break;
                    }
                }
                strlist_free(&lines);
                break;
            }
        }
        strlist_free(&lines);
    }
    sb_puts(svg, "</g>\n");
}

static void allocate_column_widths(const u32 *counts, size_t n, double room, double *widths) {
    if (!n) return;
    double min_w = MIN_COL_W;
    if (min_w * (double)n > room) min_w = room / (double)n;

    bool *fixed = xcalloc(n, sizeof *fixed);
    for (;;) {
        double rem_room = room;
        u64 rem_total = 0;
        for (size_t i = 0; i < n; i++) {
            if (fixed[i]) rem_room -= min_w;
            else rem_total += counts[i];
        }
        bool changed = false;
        for (size_t i = 0; i < n; i++) {
            if (fixed[i]) {
                widths[i] = min_w;
                continue;
            }
            double w = rem_total ? rem_room * (double)counts[i] / (double)rem_total : rem_room / (double)n;
            if (w < min_w) {
                fixed[i] = true;
                widths[i] = min_w;
                changed = true;
            } else {
                widths[i] = w;
            }
        }
        if (!changed) break;
    }
    free(fixed);
}

void status_render_svg(const StatusReport *r, StrBuf *out) {
    size_t nfuncs = r->funcs.len;
    size_t rows = nfuncs ? (nfuncs + LEFT_COLS - 1) / LEFT_COLS : 1;
    int map_h = (int)(rows * CELL_PX);
    if (map_h < MIN_MAP_H) map_h = MIN_MAP_H;
    int svg_h = TOP_Y + map_h + MARGIN;

    double fn_pct = pct(r->total.matched_functions, r->total.total_functions);
    double code_pct = pct(r->total.matched_code, r->total.total_code);
    double data_pct = pct(r->total.matched_data, r->total.total_data);

    sb_printf(out,
              "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\" "
              "font-family=\"Verdana,Geneva,sans-serif\">\n",
              SVG_W, svg_h, SVG_W, svg_h);
    sb_puts(out,
            "<defs>\n"
            "<style>text{font-family:Verdana,Geneva,sans-serif;fill:" COL_TEXT
            "}.lbl{stroke:" COL_BG ";stroke-width:3;paint-order:stroke}.b{font-weight:bold}.i{font-style:italic}"
            ".m{fill:" COL_MUTED "}</style>\n"
            "<pattern id=\"cd\" width=\"2\" height=\"2\" patternUnits=\"userSpaceOnUse\">"
            "<rect width=\"1.6\" height=\"1.6\" fill=\"" COL_DONE "\"/></pattern>\n"
            "<pattern id=\"cp\" width=\"2\" height=\"2\" patternUnits=\"userSpaceOnUse\">"
            "<rect width=\"1.6\" height=\"1.6\" fill=\"" COL_PROG "\"/></pattern>\n"
            "<pattern id=\"co\" width=\"2\" height=\"2\" patternUnits=\"userSpaceOnUse\">"
            "<rect width=\"1.6\" height=\"1.6\" fill=\"" COL_ORIG "\"/></pattern>\n"
            "<pattern id=\"hatch\" width=\"6\" height=\"6\" patternUnits=\"userSpaceOnUse\" "
            "patternTransform=\"rotate(45)\"><rect width=\"6\" height=\"6\" fill=\"" COL_HATCH "\"/>"
            "<rect width=\"3\" height=\"6\" fill=\"" COL_ORIG "\"/></pattern>\n"
            "</defs>\n");
    sb_printf(out, "<rect width=\"%d\" height=\"%d\" fill=\"" COL_BG "\"/>\n", SVG_W, svg_h);

    char b1[32], b2[32], b3[32];
    snprintf(b1, sizeof b1, "%.1f%%", fn_pct);
    snprintf(b2, sizeof b2, "%.1f%%", code_pct);
    snprintf(b3, sizeof b3, "%.1f%%", data_pct);
    int bx = MARGIN;
    bx += emit_badge(out, bx, "functions", b1, COL_BADGE) + 8;
    bx += emit_badge(out, bx, "code", b2, COL_BADGE) + 8;
    emit_badge(out, bx, "data", b3, COL_BADGE);

    emit_legend(out, (double)RIGHT_X, 16);

    sb_printf(out,
              "<text x=\"%d\" y=\"%d\" font-size=\"13\">Matched (the gate claimed set): %.1f%% (%u of %u functions), "
              "%u in progress</text>\n",
              MARGIN, TOP_Y - 8, fn_pct, r->total.matched_functions, r->total.total_functions,
              r->total.in_progress_functions);

    /* Left map: address-ordered grid, filled with the majority state and overlaid with merged 2D paths. */
    sb_printf(out, "<g transform=\"translate(%d,%d)\">\n", MARGIN, TOP_Y);
    if (nfuncs > 0) {
        size_t n_matched = 0, n_orig = 0;
        for (size_t i = 0; i < nfuncs; i++) {
            if (r->funcs.data[i].state == STATUS_FUNC_MATCHED) n_matched++;
            else if (r->funcs.data[i].state == STATUS_FUNC_ORIGINAL) n_orig++;
        }
        StatusFuncState base = n_matched > n_orig ? STATUS_FUNC_MATCHED : STATUS_FUNC_ORIGINAL;
        const char *base_pat = base == STATUS_FUNC_MATCHED ? "cd" : "co";
        size_t full_rows = nfuncs / LEFT_COLS;
        size_t rem = nfuncs % LEFT_COLS;
        if (full_rows > 0) {
            sb_printf(out, "<rect width=\"%d\" height=\"%zu\" fill=\"url(#%s)\"/>\n", LEFT_W, full_rows * CELL_PX,
                      base_pat);
        }
        if (rem > 0) {
            sb_printf(out, "<rect y=\"%zu\" width=\"%zu\" height=\"%d\" fill=\"url(#%s)\"/>\n", full_rows * CELL_PX,
                      rem * CELL_PX, CELL_PX, base_pat);
        }
        if (base != STATUS_FUNC_ORIGINAL) emit_state_path(out, r, STATUS_FUNC_ORIGINAL, "co");
        emit_state_path(out, r, STATUS_FUNC_PROGRESS, "cp");
        if (base != STATUS_FUNC_MATCHED) emit_state_path(out, r, STATUS_FUNC_MATCHED, "cd");
    }
    sb_puts(out, "</g>\n");

    /* Right map: one column per non-empty category, squarified treemap of units inside each. */
    VEC(size_t) col_cats = {0};
    VEC(u32) col_counts = {0};
    for (size_t ci = 0; ci < r->categories.len; ci++) {
        u32 cat_total = 0;
        for (size_t ui = 0; ui < r->units.len; ui++) {
            if (strcmp(r->units.data[ui].category, r->categories.data[ci].id) == 0) cat_total += r->units.data[ui].total;
        }
        if (cat_total > 0) {
            vec_push(&col_cats, ci);
            vec_push(&col_counts, cat_total);
        }
    }

    if (col_cats.len > 0) {
        double room = (double)(RIGHT_W - COL_GAP * ((int)col_cats.len - 1));
        double *col_w = xmalloc(col_cats.len * sizeof *col_w);
        allocate_column_widths(col_counts.data, col_cats.len, room, col_w);

        double cx = (double)RIGHT_X;
        for (size_t k = 0; k < col_cats.len; k++) {
            const StatusCategory *cat = &r->categories.data[col_cats.data[k]];
            double cw = col_w[k];
            u32 c_total = col_counts.data[k];
            u32 c_matched = cat->m.matched_functions;
            double cpct = pct(c_matched, c_total);

            /* Column header */
            sb_puts(out, "<g><title>");
            xml_escape(out, cat->name);
            sb_printf(out, " (%s): %u of %u functions matched (%.1f%%)</title>\n", cat->id, c_matched, c_total, cpct);
            char abbr3[8], abbr1[8];
            snprintf(abbr3, sizeof abbr3, "%.3s", cat->name[0] ? cat->name : "?");
            snprintf(abbr1, sizeof abbr1, "%c", cat->name[0] ? cat->name[0] : '?');
            const char *titles[4] = {cat->name, cat->id, abbr3, abbr1};
            for (int t = 0; t < 4; t++) {
                if (status_text_width(titles[t], 12, true) <= cw - 2.0 || t == 3) {
                    emit_label(out, cx, (double)(TOP_Y + 12), titles[t], 12, "lbl b");
                    break;
                }
            }
            char s0[64], s1[64], s2[32];
            snprintf(s0, sizeof s0, "%.1f%% matched, %u functions", cpct, c_total);
            snprintf(s1, sizeof s1, "%.1f%% of %u", cpct, c_total);
            snprintf(s2, sizeof s2, "%.0f%%", cpct);
            const char *subs[3] = {s0, s1, s2};
            for (int s = 0; s < 3; s++) {
                if (status_text_width(subs[s], 11, false) <= cw - 2.0) {
                    emit_label(out, cx, (double)(TOP_Y + 26), subs[s], 11, "lbl m");
                    break;
                }
            }
            sb_puts(out, "</g>\n");

            /* Collect blocks: each started unit as a solid block; unstarted units grouped into one hatched block. */
            VEC(MapBlock) blocks = {0};
            u32 unstarted_funcs = 0, unstarted_units = 0;
            for (size_t ui = 0; ui < r->units.len; ui++) {
                const StatusUnit *u = &r->units.data[ui];
                if (u->total == 0 || strcmp(u->category, cat->id) != 0) continue;
                if (u->matched > 0 || u->in_progress > 0) {
                    MapBlock *b = vec_push_zero(&blocks);
                    b->name = u->short_name;
                    b->full_name = u->name;
                    b->total = u->total;
                    b->done = u->matched;
                    b->doing = u->in_progress;
                } else {
                    unstarted_funcs += u->total;
                    unstarted_units++;
                }
            }
            if (unstarted_funcs > 0) {
                MapBlock *b = vec_push_zero(&blocks);
                b->name = "not started";
                b->full_name = cat->name;
                b->total = unstarted_funcs;
                b->unit_count = unstarted_units;
                b->is_unstarted = true;
            }
            if (blocks.len > 1) qsort(blocks.data, blocks.len, sizeof(MapBlock), cmp_block_name);

            VEC(SquarifyItem) items = {0};
            for (size_t bi = 0; bi < blocks.len; bi++) {
                SquarifyItem it = {.value = blocks.data[bi].total, .index = bi};
                vec_push(&items, it);
            }
            SquarifyRectVec rects = {0};
            status_squarify(items.data, items.len, cx, (double)(TOP_Y + COL_HEADER), cw,
                            (double)(map_h - COL_HEADER), &rects);
            for (size_t ri = 0; ri < rects.len; ri++) {
                const SquarifyRect *rc = &rects.data[ri];
                emit_block(out, &blocks.data[rc->index], rc->x, rc->y, rc->w, rc->h);
            }
            vec_free(&rects);
            vec_free(&items);
            vec_free(&blocks);
            cx += cw + (double)COL_GAP;
        }
        free(col_w);
    }

    vec_free(&col_cats);
    vec_free(&col_counts);
    sb_puts(out, "</svg>\n");
}

/* ---- Markdown and README rendering ----------------------------------------------------------------------------- */

static void emit_table_row(StrBuf *out, const char *label, const StatusMeasures *m, bool bold) {
    const char *b = bold ? "**" : "";
    sb_printf(out, "| %s%s%s | %s%u of %u (%.1f%%)%s | %s%llu KB of %llu KB (%.1f%%)%s | %s%llu KB of %llu KB (%.1f%%)%s | %s%u of %u%s |\n",
              b, label, b,
              b, m->matched_functions, m->total_functions, pct(m->matched_functions, m->total_functions), b,
              b, (unsigned long long)bytes_to_kb(m->matched_code), (unsigned long long)bytes_to_kb(m->total_code),
              pct(m->matched_code, m->total_code), b,
              b, (unsigned long long)bytes_to_kb(m->matched_data), (unsigned long long)bytes_to_kb(m->total_data),
              pct(m->matched_data, m->total_data), b,
              b, m->complete_units, m->total_units, b);
}

void status_render_markdown(const StatusReport *r, const char *img_rel, StrBuf *out) {
    sb_puts(out, "# Status\n\n");
    sb_printf(out, "![Progress map](%s)\n\n", img_rel);
    sb_puts(out, "| Category | Functions | Code | Data | Complete units |\n");
    sb_puts(out, "|---|---:|---:|---:|---:|\n");
    for (size_t i = 0; i < r->categories.len; i++) {
        const StatusCategory *c = &r->categories.data[i];
        char *label = xprintf("%s (`%s`)", c->name, c->id);
        emit_table_row(out, label, &c->m, false);
        free(label);
    }
    emit_table_row(out, "Total", &r->total, true);
    sb_puts(out,
            "\n"
            "Generated from `build/report/report.json` by `progress.exe status` ([progress.md](progress.md)). Every "
            "figure comes from the byte gate (`match.exe --gate --report`, [match.md](match.md)): a function or global "
            "counts only when the gate splices its bytes and referents identically into a copy of "
            "`SniperV2_CLI_Debug.exe` and it passes the code rules (claimed annotations without `// stop:` or "
            "`// pending:`, compiler-generated functions, shared header constants and `$initializer$` pointers). Code "
            "bytes sum each function's section contribution (code and RTC descriptors); data bytes sum each module's "
            "globals and kept vtables. In the map, green is matched (counted by the gate), yellow-green is in progress "
            "(compiled with non-zero instruction similarity, not counted), grey is not started inside a started unit, "
            "and hatched blocks hold the units with no compiled functions yet. A unit is complete when every function "
            "and global of its module counts and the unit compiles with no `EXTRA` item, failed claim, `.rtc` mismatch "
            "or annotation error. An initializer pointer of a template's static that the linker dropped for another "
            "module's copy (`MERGED`, shown from the object, the PDB and the image) is not an `EXTRA` item and is not "
            "counted.\n");
}

void status_render_readme_block(const StatusReport *r, const char *img_rel, const char *eol, StrBuf *out) {
    sb_printf(out, "![Progress map](%s)%s%s", img_rel, eol, eol);
    sb_printf(out,
              "<sub>Left: every function of `SniperV2_CLI_Debug.exe` in address order; green is matched (the byte "
              "gate's claimed set), yellow-green is in progress (compiled, not counted), grey is not started. Right: "
              "every started unit sized by its functions, in one column per category, filled from the bottom with its "
              "matched and in-progress shares; hatched blocks hold the units not started yet.</sub>%s%s",
              eol, eol);
    sb_printf(out, "%u of %u functions matched (%.1f%%), %llu of %llu KB of code.%s", r->total.matched_functions,
              r->total.total_functions, pct(r->total.matched_functions, r->total.total_functions),
              (unsigned long long)bytes_to_kb(r->total.matched_code),
              (unsigned long long)bytes_to_kb(r->total.total_code), eol);
}

/* ---- The README's banner -------------------------------------------------------------------------------------- */

static void grouped(u64 n, char *out, size_t cap) {
    char digits[32];
    snprintf(digits, sizeof digits, "%llu", (unsigned long long)n);
    size_t len = strlen(digits), o = 0;
    for (size_t i = 0; i < len && o + 2 < cap; i++) {
        if (i && (len - i) % 3 == 0) out[o++] = ' ';
        out[o++] = digits[i];
    }
    out[o] = 0;
}

void status_banner_figures(const StatusReport *r, StatusBannerFigure out[2]) {
    char matched[32], total[32];
    grouped(r->total.matched_functions, matched, sizeof matched);
    grouped(r->total.total_functions, total, sizeof total);
    out[0].key = "functions";
    snprintf(out[0].text, sizeof out[0].text, "%s / %s", matched, total);
    out[0].share = pct(r->total.matched_functions, r->total.total_functions) / 100.0;
    out[1].key = "code";
    snprintf(out[1].text, sizeof out[1].text, "%.1f %%", pct(r->total.matched_code, r->total.total_code));
    out[1].share = pct(r->total.matched_code, r->total.total_code) / 100.0;
}

/* The start of the value of attribute name="..." within [tag, end), or NULL. */
static const char *attribute_at(const char *tag, const char *end, const char *name) {
    char key[48];
    snprintf(key, sizeof key, " %s=\"", name);
    const char *p = strstr(tag, key);
    return p && p < end ? p + strlen(key) : NULL;
}

static double attribute(const char *tag, const char *end, const char *name) {
    const char *p = attribute_at(tag, end, name);
    return p ? strtod(p, NULL) : 0.0;
}

static const StatusBannerFigure *figure_of(const char *tag, const char *end, const char *name,
                                           const StatusBannerFigure *values, size_t n) {
    const char *p = attribute_at(tag, end, name);
    const char *q = p ? strchr(p, '"') : NULL;
    if (!q || q >= end) return NULL;
    for (size_t i = 0; i < n; i++)
        if (strlen(values[i].key) == (size_t)(q - p) && memcmp(p, values[i].key, (size_t)(q - p)) == 0)
            return &values[i];
    return NULL;
}

void status_fill_banner(const char *svg, const StatusBannerFigure *values, size_t n, StrBuf *out) {
    const char *at = svg;
    for (;;) {
        const char *g = strstr(at, "<g data-figure=\""), *r = strstr(at, "<rect data-bar=\"");
        const char *next = !g ? r : !r ? g : g < r ? g : r;
        if (!next) break;
        const char *close = strchr(next, '>');
        if (!close) break;
        if (next == g) {
            const char *end = strstr(close, "</g>");
            if (!end) break;
            sb_append(out, at, (size_t)(close + 1 - at));
            const StatusBannerFigure *f = figure_of(next, close, "data-figure", values, n);
            if (!f) {
                sb_append(out, close + 1, (size_t)(end - close - 1));
            } else {
                double advance = attribute(next, close, "data-advance");
                double x = attribute(next, close, "data-end") -
                           ((double)strlen(f->text) * advance - attribute(next, close, "data-spacing"));
                for (const char *c = f->text; *c; c++) {
                    if (*c != ' ') sb_printf(out, "<use href=\"#figure-glyph-%x\" x=\"%.1f\"/>", (unsigned char)*c, x);
                    x += advance;
                }
            }
            sb_puts(out, "</g>");
            at = end + 4;
        } else {
            const StatusBannerFigure *f = figure_of(next, close, "data-bar", values, n);
            const char *w = strstr(next, " width=\"");
            const char *we = w && w < close ? strchr(w + 8, '"') : NULL;
            if (!f || !we || we > close) {
                sb_append(out, at, (size_t)(close + 1 - at));
            } else {
                double width = attribute(next, close, "data-full") * f->share;
                sb_append(out, at, (size_t)(w + 8 - at));
                sb_printf(out, "%.1f", width < 6 ? 6.0 : width);
                sb_append(out, we, (size_t)(close + 1 - we));
            }
            at = close + 1;
        }
    }
    sb_puts(out, at);
}

bool status_rewrite_readme_text(const char *path, const char *readme_text, const StatusReport *r, const char *img_rel,
                                StrBuf *out) {
    const char *begin = strstr(readme_text, MARKER_BEGIN);
    if (!begin) return err_set("%s: missing marker %s", path, MARKER_BEGIN);
    const char *after_begin = begin + strlen(MARKER_BEGIN);
    const char *end = strstr(after_begin, MARKER_END);
    if (!end) return err_set("%s: missing marker %s", path, MARKER_END);

    /* Advance past the end of the MARKER_BEGIN line. */
    if (*after_begin == '\r' && after_begin[1] == '\n') after_begin += 2;
    else if (*after_begin == '\n') after_begin += 1;

    const char *eol = strstr(readme_text, "\r\n") ? "\r\n" : "\n";

    sb_append(out, readme_text, (size_t)(after_begin - readme_text));
    status_render_readme_block(r, img_rel, eol, out);
    sb_puts(out, end);
    return true;
}
