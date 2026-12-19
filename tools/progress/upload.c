/* The pure parts of progress.exe's upload (upload.h). */
#include <string.h>

#include "sev2/json.h"
#include "upload.h"

void url_encode(StrBuf *out, const char *s) {
    static const char hex[] = "0123456789ABCDEF";
    for (const u8 *p = (const u8 *)s; *p; p++) {
        u8 c = *p;
        bool keep = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' ||
                    c == '.' || c == '_' || c == '~';
        if (keep) {
            sb_putc(out, (char)c);
        } else {
            sb_putc(out, '%');
            sb_putc(out, hex[c >> 4]);
            sb_putc(out, hex[c & 15]);
        }
    }
}

bool report_check(const char *name, const u8 *data, size_t size) {
    if (size == 0) return err_set("%s: the report is empty", name);
    if (data[0] != '{')
        return err_set("%s: the report does not start with '{' (objdiff would read it as protobuf, not JSON)", name);
    Json *root = json_parse((const char *)data, size, name);
    if (!root) return false;
    u64 version = 0;
    bool ok = json_get_u64(root, "version", &version);
    json_free(root);
    if (!ok) return err_set("%s: the report has no top-level \"version\"", name);
    if (version != 2) return err_set("%s: the report is version %llu, expected 2", name, (unsigned long long)version);
    return true;
}

void token_redact(StrBuf *out, const char *token) {
    size_t n = strlen(token);
    sb_append(out, token, n < 3 ? n : 3);
    sb_puts(out, "\xE2\x80\xA6");
}
