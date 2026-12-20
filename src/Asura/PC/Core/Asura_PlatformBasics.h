#pragma once

#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include <limits.h>

// guess: the PCH includes windows.h and mmsystem.h but omits the RPC, OLE and Winsock headers.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <mmsystem.h>
#include <ntverp.h>
