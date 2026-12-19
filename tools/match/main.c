/* match.exe: compiles a unit and compares its functions with the target exe. Not written yet. */
#include <stdio.h>

#include "sev2/base.h"

static int run(int argc, char **argv) {
    (void)argc;
    (void)argv;
    fprintf(stderr, "match: not implemented yet\n");
    return 2;
}

SEV2_MAIN(run)
