#ifndef ZUTIL_H
#define ZUTIL_H

#include "zlib.h"

#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

#ifndef local
#define local static
#endif

typedef unsigned char uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned int ulg;

extern const char * const z_errmsg[10];

#define ERR_MSG(err) z_errmsg[Z_NEED_DICT - (err)]
#define ERR_RETURN(strm, err) { (strm)->msg = ERR_MSG(err); return (err); }

#define DEF_MEM_LEVEL 8
#define MIN_MATCH 3
#define MAX_MATCH 258
#define PRESET_DICT 0x20
#define OS_CODE 0x0b

#define zmemcpy memcpy
#define zmemzero(dest, len) memset((dest), 0, (len))

#define ZALLOC(strm, items, size) ((strm)->zalloc((strm)->opaque, (items), (size)))
#define ZFREE(strm, addr) ((strm)->zfree((strm)->opaque, (addr)))
#define TRY_FREE(s, p) { if (p) ZFREE(s, p); }

voidpf zcalloc OF((voidpf opaque, unsigned items, unsigned size));
void zcfree OF((voidpf opaque, voidpf ptr));

#endif
