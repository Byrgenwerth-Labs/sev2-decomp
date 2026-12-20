#ifndef ZCONF_H
#define ZCONF_H

#define MAX_WBITS 15
#define MAX_MEM_LEVEL 9

#include <stddef.h>

#ifndef OF
#define OF(args) args
#endif

#ifndef ZEXTERN
#define ZEXTERN extern
#endif

#ifndef ZEXPORT
#define ZEXPORT
#endif

#ifndef ZEXPORTVA
#define ZEXPORTVA
#endif

#ifndef FAR
#define FAR
#endif

typedef unsigned char Byte;
typedef unsigned int uInt;
typedef unsigned int uLong;
typedef Byte FAR Bytef;
typedef char FAR charf;
typedef int FAR intf;
typedef uInt FAR uIntf;
typedef uLong FAR uLongf;
typedef void const *voidpc;
typedef void FAR *voidpf;
typedef void *voidp;

#ifndef z_off_t
#define z_off_t int
#endif

#endif
