/* Path rewrites from the original build machine to this one (config/paths.tsv).
 *
 * Each rule maps an original prefix to a replacement. Lines starting with '#' and empty lines are skipped; a rule
 * is "<original_prefix><TAB><replacement>", taken literally (no TSV escapes: the paths hold backslashes). In the
 * replacement, ${root} is the repository root and ${name} the string member `name` of config/local.json.
 * Prefixes are compared case-insensitively, the longest one first. */
#pragma once
#include "base.h"
#include "json.h"

typedef struct {
    char *from; /* original prefix */
    char *to;   /* its replacement, ${...} expanded */
} PathRule;

typedef struct {
    PathRule *rules; /* longest `from` first */
    size_t count;
} PathMap;

/* Parses rules from text; `local` (config/local.json, may be NULL) and `root` (may be NULL) expand ${...}. An
 * unknown ${name} fails naming the line. */
bool pathmap_parse(PathMap *m, const char *text, const char *source, const Json *local, const char *root);
/* config/paths.tsv, with config/local.json and the repository root. */
bool pathmap_load_default(PathMap *m);
/* path rewritten by the longest matching rule (allocated), or NULL when no rule applies. */
char *pathmap_apply(const PathMap *m, const char *path);
/* The reverse: a local path back to its original form (allocated), or NULL. */
char *pathmap_unapply(const PathMap *m, const char *path);
void pathmap_free(PathMap *m);
