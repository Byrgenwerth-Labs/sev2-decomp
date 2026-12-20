#pragma once

#include "Core/Memory/Asura_Platform_Mem.h"

class Asura_Mem {
public:
    static int Compare(const void *, const void *, unsigned int);
    // addr: 0x00B479B0
    static void *Copy(void *, const void *, unsigned int);
    static void *SafeCopy(void *, const void *, unsigned int);
    static void *Move(void *, const void *, unsigned int);
    static void *Set(void *, int, unsigned int);
    static void PreFetchData(const void *, const unsigned int);
    static void Prefetch128Bytes(const void *, unsigned int);
private:
    static bool s_bEnablePrefetch;
    static void Check_Compare(const void *, const void *, unsigned int);
    static void Check_Copy(void *, const void *, unsigned int);
    static void Check_SafeCopy(void *, const void *, unsigned int);
    static void Check_Move(void *, const void *, unsigned int);
    static void Check_Set(void *, int, unsigned int);
    static int Platform_Compare(const void *, const void *, unsigned int);
    static void *Platform_Copy(void *, const void *, unsigned int);
    static void *Platform_SafeCopy(void *, const void *, unsigned int);
    static void *Platform_Move(void *, const void *, unsigned int);
    static void *Platform_Set(void *, int, unsigned int);
    static void Platform_PreFetchData(const void *, const unsigned int);
    static void Platform_Prefetch128Bytes(const void *, unsigned int);
};
