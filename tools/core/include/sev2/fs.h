/* Files and paths. Paths are UTF-8; the Win32 calls inside are the wide ones, with the \\?\ prefix added for
 * absolute paths so that long paths work. Failures set err_msg with the path. */
#pragma once
#include "base.h"
#include "vec.h"

/* The whole file, allocated, with a NUL after the last byte (so a text file is a C string). */
bool fs_read(const char *path, u8 **data, size_t *size);

typedef enum {
    FS_TEXT_UTF8 = 0,
    FS_TEXT_UTF8_BOM,
    FS_TEXT_UTF16LE,
    FS_TEXT_UTF16BE,
} FsTextEncoding;

/* Reads a source/text file into a NUL-terminated UTF-8 buffer, decoding UTF-16LE/BE (by BOM) and stripping any
 * leading UTF-8 BOM. Sets *enc_out (when non-NULL) to the file's detected encoding. */
bool fs_read_text(const char *path, char **text_out, size_t *len_out, FsTextEncoding *enc_out);

/* Writes to "<path>.tmp<pid>" in the same folder, then renames it over path: readers never see a partial file. */
bool fs_write_atomic(const char *path, const void *data, size_t size);

bool fs_mkdirs(const char *path); /* creates the folder and its missing parents; an existing folder is fine */
bool fs_exists(const char *path); /* a file or a folder */
bool fs_is_dir(const char *path);
bool fs_is_file(const char *path);
bool fs_size(const char *path, u64 *size);
bool fs_mtime(const char *path, u64 *mtime); /* last write time, FILETIME units (100 ns since 1601, UTC) */
bool fs_stat(const char *path, u64 *size, u64 *mtime); /* both, from one call */
u64 fs_now(void); /* the time now (FILETIME units): a file written after the call has a last write time >= it */
bool fs_remove(const char *path);            /* a file; a missing file is fine */

/* Every file under dir, recursively, as paths joined to dir, sorted by byte order. Folders are not listed. */
bool fs_list_files(const char *dir, StrList *out);

char *fs_cwd(void);                   /* the current directory, allocated */
char *fs_abspath(const char *path);   /* absolute and normalised, allocated */

/* ---- paths: pure string operations ----------------------------------------------------------------------------
 * path_normalise turns '/' into '\', drops "." components and doubled separators, and resolves ".." against the
 * component before it (a leading ".." of a relative path stays). A drive ("C:"), a root ('\') and a UNC prefix
 * ("\\server") are kept. */
char *path_normalise(const char *path);
char *path_join(const char *dir, const char *name); /* name if it is absolute, else dir\name, normalised */
bool path_is_absolute(const char *path);            /* "C:\...", "\..." or "\\server\..." */
const char *path_basename(const char *path);        /* the part after the last separator (a view into path) */
char *path_dirname(const char *path);               /* everything before the last separator ("" if none) */
const char *path_ext(const char *path);             /* the basename's extension with its dot, or "" */
