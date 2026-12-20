/* pdbx.exe: the target's PDB as tables (docs/pdb-tables.md) and lookups over them (docs/pdbx.md).
 *
 *   pdbx.exe extract [--force]          writes build/pdb/*.tsv; skipped when every table is newer than the PDB, the
 *                                       exe and pdbx.exe itself, unless --force
 *   pdbx.exe func <0xVA|name|decorated> the function card: sizes, signature, module, frame, locals, line table
 *   pdbx.exe module <object|index|path> the module card: command line, functions, globals, contributions
 *   pdbx.exe type <name|0xTI> [--module <obj>] a class, struct, union or enum as a C++ declaration with offsets
 *   pdbx.exe skeleton <object|path> [--lift]  a starting .cpp for a module, functions on their original lines
 *   pdbx.exe header <path|substring>    a draft of one header: its inline functions on their lines, its classes
 *   pdbx.exe header --list [pattern]    the project headers with their counts, most inline functions first
 *   pdbx.exe find <pattern>             functions, publics, globals and types by name (substring or * ? glob)
 *   pdbx.exe pick [options]               the modules to reconstruct next (docs/pdbx.md)
 *   pdbx.exe xref [--from] <0xVA|name>  the references to a procedure or global, or what a procedure refers to
 *   pdbx.exe lift [target] [--all-trivial] [--stats]  lift VC9 -Od machine code to C++ body drafts
 *   pdbx.exe place <header> <0xVA> [--from <file>] [--write]  place an inline function at its PDB line in a header
 *   pdbx.exe place --missing <header> [--object <obj>] [--write]  place every missing inline function of a header
 *   pdbx.exe linecheck [<file>...]      check // match: function opening-brace lines against the PDB
 *   pdbx.exe linealign <file>... [--write]  align // match: function opening braces to PDB lines in blank gaps
 *
 * The inputs are config/local.json's "pdb" and "exe" and the tables go to build/pdb/; --pdb, --exe and --out
 * override them. The lookups extract first when the tables are missing or stale. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <windows.h>

#include "pdbx.h"
#include "sev2/config.h"
#include "sev2/fs.h"
#include "sev2/win.h"

static int usage(void) {
    fprintf(stderr, "usage: pdbx.exe extract [--force]\n"
                    "       pdbx.exe func <0xVA|name|decorated name> [<0xVA|name> ...]\n"
                    "       pdbx.exe module <object|index|path substring> [--cards]\n"
                    "       pdbx.exe type <name|0xTI> [--module <object|index|path>]\n"
                    "       pdbx.exe skeleton <object|path substring> [--lift]\n"
                    "       pdbx.exe header <path|substring>\n"
                    "       pdbx.exe header --list [pattern]\n"
                    "       pdbx.exe header --bank [--top N | --all | <path>...] [--out <folder>] [--dry-run] [--verify]\n"
                    "       pdbx.exe find <pattern>\n"
                    "       pdbx.exe pick [--top N] [--max-procs N] [--category asura|game|axon|middleware]\n"
                    "                     [--include-existing] [--include-empty] [--lanes K] | --missing-headers [--top N]\n"
                    "       pdbx.exe xref <0xVA|name> [--kind call|jmp|addr|data] [--max N]\n"
                    "       pdbx.exe xref --from <0xVA|name> [--max N]\n"
                    "       pdbx.exe lift [<0xVA|name|object|path substring> ...] [--all-trivial] [--stats] [--max N]\n"
                    "       pdbx.exe place <header> <0xVA> [--from <file>] [--write]\n"
                    "       pdbx.exe place --missing <header> [--object <obj>] [--write]\n"
                    "       pdbx.exe linecheck [<file|dir>...]\n"
                    "       pdbx.exe linealign <file|dir>... [--write] [--no-statements]\n"
                    "       pdbx.exe stop <file> <0xVA|name> \"<reason>\" [--write]\n"
                    "       pdbx.exe stop --lift <file> <0xVA|name> [--write]\n"
                    "       pdbx.exe data <0xVA|name> [--count N] [--as float|double|int|uint|str|wstr|bytes]\n"
                    "options: --pdb <file> --exe <file> --out <folder> (default: config/local.json, build/pdb)\n");
    return 2;
}

/* these commands read their own options: every argument after the command goes to them */
static bool own_options(const char *cmd) {
    return strcmp(cmd, "func") == 0 || strcmp(cmd, "module") == 0 || strcmp(cmd, "type") == 0 ||
           strcmp(cmd, "data") == 0 || strcmp(cmd, "pick") == 0 || strcmp(cmd, "xref") == 0 ||
           strcmp(cmd, "lift") == 0 || strcmp(cmd, "skeleton") == 0 || strcmp(cmd, "header") == 0 ||
           strcmp(cmd, "place") == 0 || strcmp(cmd, "linecheck") == 0 || strcmp(cmd, "linealign") == 0 ||
           strcmp(cmd, "stop") == 0;
}

static char *self_path(void) {
    static wchar_t buf[32768];
    DWORD n = GetModuleFileNameW(NULL, buf, COUNTOF(buf));
    if (!n || n >= COUNTOF(buf)) return NULL;
    return wide_to_utf8(buf);
}

static int run(int argc, char **argv) {
    const char *pdb = NULL, *exe = NULL, *out = NULL, *cmd = NULL, *arg = NULL;
    bool force = false;
    bool header_bank = false;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--bank") == 0) header_bank = true;
    }
    char **rest = xcalloc((size_t)argc + 1, sizeof *rest); /* the arguments of a command with options of its own */
    int nrest = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--force") == 0 && !cmd) force = true;
        else if (strcmp(argv[i], "--force") == 0 && cmd && strcmp(cmd, "extract") == 0) force = true;
        else if (strcmp(argv[i], "--pdb") == 0 && i + 1 < argc) pdb = argv[++i];
        else if (strcmp(argv[i], "--exe") == 0 && i + 1 < argc) exe = argv[++i];
        else if (strcmp(argv[i], "--out") == 0 && i + 1 < argc &&
                 !(cmd && strcmp(cmd, "header") == 0 && header_bank))
            out = argv[++i];
        else if (!cmd) cmd = argv[i];
        else if (own_options(cmd)) rest[nrest++] = argv[i];
        else if (!arg) arg = argv[i];
        else return usage();
    }
    if (!cmd) return usage();
    bool extract = strcmp(cmd, "extract") == 0;
    if (!extract && !own_options(cmd) && !arg) return usage();

    Config local = {0};
    if (!pdb || !exe) {
        if (!config_load(&local, "local.json")) fatal("%s", err_msg());
        if (!pdb && !(pdb = config_str(&local, "pdb"))) fatal("%s", err_msg());
        if (!exe && !(exe = config_str(&local, "exe"))) fatal("%s", err_msg());
    }
    char *dir = out ? fs_abspath(out) : sev2_path("build\\pdb");
    if (!dir) fatal("%s", err_msg());
    char *self = self_path();
    const char *inputs[3] = {pdb, exe, self};
    size_t ninputs = self ? 3 : 2;

    int rc = 0;
    if (extract) {
        if (!force && pdbx_tables_fresh(dir, inputs, ninputs)) {
            printf("pdbx: the tables in %s are up to date (--force rebuilds them)\n", dir);
        } else if (!pdbx_extract(pdb, exe, dir, stdout)) {
            fprintf(stderr, "error: %s\n", err_msg());
            rc = 1;
        } else {
            printf("tables in %s\n", dir);
        }
    } else {
        if (!pdbx_tables_fresh(dir, inputs, ninputs)) {
            fprintf(stderr, "pdbx: extracting the tables to %s\n", dir);
            if (!pdbx_extract(pdb, exe, dir, NULL)) fatal("%s", err_msg());
        }
        Tables ts;
        memset(&ts, 0, sizeof ts);
        ts.dir = dir;
        ts.exe = exe;
        if (strcmp(cmd, "func") == 0) rc = cmd_func(&ts, nrest, rest);
        else if (strcmp(cmd, "module") == 0) rc = cmd_module(&ts, nrest, rest);
        else if (strcmp(cmd, "type") == 0) rc = cmd_type(&ts, nrest, rest);
        else if (strcmp(cmd, "skeleton") == 0) rc = cmd_skeleton(&ts, nrest, rest);
        else if (strcmp(cmd, "header") == 0) rc = cmd_header(&ts, nrest, rest);
        else if (strcmp(cmd, "find") == 0) rc = cmd_find(&ts, arg);
        else if (strcmp(cmd, "pick") == 0) rc = cmd_pick(&ts, nrest, rest);
        else if (strcmp(cmd, "xref") == 0) rc = cmd_xref(&ts, nrest, rest);
        else if (strcmp(cmd, "lift") == 0) rc = cmd_lift(&ts, nrest, rest);
        else if (strcmp(cmd, "place") == 0) rc = cmd_place(&ts, nrest, rest);
        else if (strcmp(cmd, "linecheck") == 0) rc = cmd_linecheck(&ts, nrest, rest);
        else if (strcmp(cmd, "linealign") == 0) rc = cmd_linealign(&ts, nrest, rest);
        else if (strcmp(cmd, "stop") == 0) rc = cmd_stop(&ts, nrest, rest);
        else if (strcmp(cmd, "data") == 0) rc = cmd_data(&ts, nrest, rest);
        else rc = usage();
    }
    free(rest);
    free(self);
    free(dir);
    config_free(&local);
    return rc;
}

SEV2_MAIN(run)
