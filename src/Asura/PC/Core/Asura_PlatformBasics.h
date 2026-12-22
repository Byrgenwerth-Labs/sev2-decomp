#pragma once

#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include <limits.h>
#define _WIN32_WINNT 0x0501 // guess: that it stands here; the PDB's SDK types prove the value, no command line sets it
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <mmsystem.h>
#include <ntverp.h>

typedef unsigned int ptr_uint;
// guess: the engine's own types, named in its asserts (units that read no winsock header use them); their header is inferred
typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned int uint32;
typedef __int64 int64;
typedef unsigned __int64 uint64;
