/* Internal interfaces shared between bank.c, bank_sdk.c and bank_verify.c.
 * Kept separate from pdbx.h so bank_verify.c can include match.h without PdbModule name clashes. */
#pragma once
#include "sev2/base.h"
#include "sev2/map.h"
#include "sev2/vec.h"

/* ---- SDK header scanner (bank_sdk.c) --------------------------------------------------------------------------- */
typedef struct {
    StrMap type_header; /* type name -> index + 1 into headers (0 not present); headers[idx] == "" means PCH */
    StrMap type_rank;   /* type name -> best rank seen (lower is better) */
    StrList headers;    /* distinct header names (headers[0] == "") */
    StrMap header_id;   /* header name -> index into headers */
} SdkIndex;

/* Scans the SDK include folders from config/local.json (vc9, winsdk, dxsdk).
 * When `used_sdk_files` is non-NULL (lowercase basenames / relative paths from files.tsv outside the project),
 * restricts scanning outside the PCH closure to headers the project actually read (avoiding false matches from
 * unused COM/MMC/GDI+ headers). */
void sdk_index_build(SdkIndex *sdk, const StrMap *used_sdk_files);
void sdk_index_free(SdkIndex *sdk);
/* NULL when `name` is not an SDK type; "" when already provided by Sniper2_PC_PCH.h (<windows.h> etc.);
 * otherwise the header name for `#include <...>`, e.g. "d3d9.h" or "stdio.h". */
const char *sdk_index_lookup(const SdkIndex *sdk, const char *name);

/* ---- Header verifier (bank_verify.c) --------------------------------------------------------------------------- */
typedef struct {
    char *include_path; /* e.g. "Core/Asura_Handle.h" (or "../PC/..." if outside the 8 include roots) */
    char *shown_path;   /* repository-relative path */
    char *abs_path;     /* absolute path to written file on disk (used when outside the 8 include roots) */
    bool ok;
    char *first_error;  /* first error line from cl.exe when !ok, else NULL */
} VerifyItem;

/* Compiles each written header in a scratch unit under build\ using match's compile machinery and the real PCH.
 * `out_dir` is the bank output root; when it differs from <repo>\src, its 8 include roots are prepended to -I.
 * `jobs` == 0 picks pool_cpu_count() capped at 16. Returns false on setup or PCH build failure (err_msg set). */
bool bank_verify_headers(const char *out_dir, VerifyItem *items, size_t nitems, unsigned jobs);
