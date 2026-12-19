/* pdbx.exe: extracts the target's PDB into the tables of docs/pdb-tables.md. Not written yet. */
#include <stdio.h>

#include "sev2/base.h"

static int run(int argc, char **argv) {
    (void)argc;
    (void)argv;
    fprintf(stderr, "pdbx: not implemented yet\n");
    return 2;
}

SEV2_MAIN(run)
