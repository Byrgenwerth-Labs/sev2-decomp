#include "zutil.h"

// data: 0x019C67A4
const char * const z_errmsg[10] = {
"need dictionary",
"stream end",
"",
"file error",
"stream error",
"data error",
"insufficient memory",
"buffer error",
"incompatible version",
""};












// match: 0x01435380
const char * ZEXPORT zlibVersion(void)
{
    return ZLIB_VERSION;
}
// match: 0x014353C0
uLong ZEXPORT zlibCompileFlags(void)
{
    uLong flags;

    flags = 0;
    switch (sizeof(uInt)) {
    case 2:     break;
    case 4:     flags += 1;     break;
    case 8:     flags += 2;     break;
    default:    flags += 3;
    }
    switch (sizeof(uLong)) {
    case 2:     break;
    case 4:     flags += 1 << 2;        break;
    case 8:     flags += 2 << 2;        break;
    default:    flags += 3 << 2;
    }
    switch (sizeof(voidpf)) {
    case 2:     break;
    case 4:     flags += 1 << 4;        break;
    case 8:     flags += 2 << 4;        break;
    default:    flags += 3 << 4;
    }
    switch (sizeof(z_off_t)) {
    case 2:     break;
    case 4:     flags += 1 << 6;        break;
    case 8:     flags += 2 << 6;        break;
    default:    flags += 3 << 6;
    }



















































    return flags;
}



















// match: 0x01435570
const char * ZEXPORT zError(int err)
{
    return ERR_MSG(err);
}




































































































































































// match: 0x014355C0
voidpf zcalloc(voidpf opaque, unsigned items, unsigned size)
{
    if (opaque) items += size - size;
    return sizeof(uInt) > 2 ? (voidpf)malloc(items * size) :
                              (voidpf)calloc(items, size);
}


// match: 0x01435640
void zcfree(voidpf opaque, voidpf ptr)
{
    free(ptr);
    (void)opaque; // RULE-EXCEPTION: R17, -TC -W4 -WX without Compiler.h requires silencing C4100 on opaque with zero code emitted
}
