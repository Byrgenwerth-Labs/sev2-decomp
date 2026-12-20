/* Status page and progress map generator for progress.exe status (docs/progress.md).
 *
 * Reads an objdiff version-2 report (match.exe --gate --report) and renders:
 *   - docs/status.svg: address-ordered function grid (left) and per-category unit treemap (right)
 *   - docs/status.md:  the map, per-category and total tables (functions, code, data, complete units) and definitions
 *   - README.md:       rewrites the span between <!-- status:begin --> and <!-- status:end --> */
#pragma once
#include "sev2/base.h"
#include "sev2/str.h"
#include "sev2/vec.h"

typedef enum {
    STATUS_FUNC_ORIGINAL = 0,
    STATUS_FUNC_PROGRESS = 1,
    STATUS_FUNC_MATCHED = 2,
} StatusFuncState;

typedef struct {
    u64 va;
    u64 size;
    u32 order; /* original index for deterministic tie-breaking */
    StatusFuncState state;
} StatusFunc;

typedef struct {
    u64 total_code, matched_code;
    u64 total_data, matched_data;
    u64 complete_code, complete_data;
    u32 total_functions, matched_functions, in_progress_functions;
    u32 total_units, complete_units;
    double fuzzy_match_percent;
} StatusMeasures;

typedef struct {
    char *name;       /* full unit name, e.g. "Asura/PC-CLI/Debugging/Asura_PC_PIX" */
    char *short_name; /* basename after the last '/' */
    char *category;   /* category id, e.g. "asura" */
    u32 total;
    u32 matched;
    u32 in_progress;
    bool complete;
} StatusUnit;

typedef struct {
    char *id;
    char *name;
    StatusMeasures m;
} StatusCategory;

typedef struct {
    StatusMeasures total;
    VEC(StatusCategory) categories;
    VEC(StatusUnit) units;
    VEC(StatusFunc) funcs;
} StatusReport;

/* Parses an objdiff v2 report JSON buffer into *out (err_msg set on failure). */
bool status_parse_report(const char *source, const u8 *data, size_t size, StatusReport *out);
void status_report_free(StatusReport *r);

/* Renders docs/status.svg into out (deterministic: same report, same bytes). */
void status_render_svg(const StatusReport *r, StrBuf *out);

/* Renders docs/status.md into out (img_rel is the relative image path, e.g. "status.svg"). */
void status_render_markdown(const StatusReport *r, const char *img_rel, StrBuf *out);

/* Renders the README snippet that belongs between <!-- status:begin --> and <!-- status:end -->.
 * img_rel is e.g. "docs/status.svg"; eol is "\r\n" or "\n". */
void status_render_readme_block(const StatusReport *r, const char *img_rel, const char *eol, StrBuf *out);

/* Rewrites the span between <!-- status:begin --> and <!-- status:end --> in readme_text, writing the new full
 * document into out. Returns false (err_msg set) if either marker is missing or out of order. */
bool status_rewrite_readme_text(const char *path, const char *readme_text, const StatusReport *r, const char *img_rel,
                                StrBuf *out);

/* Layout helpers exposed for unit tests. */
typedef struct {
    u64 value;
    size_t index;
} SquarifyItem;

typedef struct {
    size_t index;
    double x, y, w, h;
} SquarifyRect;

typedef VEC(SquarifyRect) SquarifyRectVec;

double status_text_width(const char *text, int size, bool bold);
bool status_wrap_name(const char *name, int size, double max_width, StrList *lines);
void status_squarify(const SquarifyItem *items, size_t count, double x, double y, double w, double h,
                     SquarifyRectVec *out);
