/* Command-line splitting as the VC9 C runtime does it (cmdline.h). */
#include "sev2/cmdline.h"
#include "sev2/str.h"

void cmdline_split(const char *line, StrList *out) {
    const char *p = line;
    StrBuf arg = {0};
    for (;;) {
        while (*p == ' ' || *p == '\t') p++;
        if (!*p) break;
        bool inquote = false;
        sb_clear(&arg);
        for (;;) {
            bool copy = true;
            size_t slashes = 0;
            while (*p == '\\') {
                p++;
                slashes++;
            }
            if (*p == '"') {
                if (slashes % 2 == 0) {
                    if (inquote && p[1] == '"') {
                        p++; /* "" inside quotes: one literal '"' */
                    } else {
                        copy = false;
                        inquote = !inquote;
                    }
                }
                slashes /= 2;
            }
            while (slashes--) sb_putc(&arg, '\\');
            if (!*p || (!inquote && (*p == ' ' || *p == '\t'))) break;
            if (copy) sb_putc(&arg, *p);
            p++;
        }
        vec_push(out, xstrdup(sb_cstr(&arg)));
    }
    sb_free(&arg);
}
