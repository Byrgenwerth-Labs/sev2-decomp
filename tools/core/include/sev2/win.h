/* UTF-8 <-> UTF-16 conversion for Win32 calls, and Win32 error texts. */
#pragma once
#include "base.h"

wchar_t *utf8_to_wide(const char *s);    /* allocated; invalid UTF-8 becomes U+FFFD */
char *wide_to_utf8(const wchar_t *s);    /* allocated; unpaired surrogates become U+FFFD */
wchar_t *win_long_path(const char *path); /* utf8_to_wide, with "\\?\" (or "\\?\UNC\") before an absolute path */
const char *win_error_text(u32 code);    /* "message (code N)", in a per-thread buffer valid until the next call */
