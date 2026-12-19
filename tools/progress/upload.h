/* The pure parts of progress.exe's upload: query encoding and the check of a report before it is sent. */
#pragma once
#include "sev2/base.h"
#include "sev2/str.h"

/* Appends s percent-encoded (RFC 3986: letters, digits and "-._~" kept, every other byte as %XX of its UTF-8). */
void url_encode(StrBuf *out, const char *s);

/* A report objdiff reads as JSON: non-empty, starting with '{', parsing as JSON with a top-level "version": 2.
 * false (err_msg says why) otherwise. */
bool report_check(const char *name, const u8 *data, size_t size);

/* Appends the bearer token redacted: its first 3 characters and an ellipsis. */
void token_redact(StrBuf *out, const char *token);
