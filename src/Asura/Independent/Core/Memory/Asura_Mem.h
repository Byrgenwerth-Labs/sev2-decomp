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

// match: 0x00CC62C0
inline int Asura_Mem::Platform_Compare(const void *pMem1, const void *pMem2, unsigned int uBytes)
{
    return memcmp(pMem1, pMem2, uBytes);
}

// match: 0x00CC6250
inline int Asura_Mem::Compare(const void *pMem1, const void *pMem2, unsigned int uBytes)
{
    Check_Compare(pMem1, pMem2, uBytes);
    return Platform_Compare(pMem1, pMem2, uBytes);
}

// match: 0x00C62820
inline void *Asura_Mem::Platform_SafeCopy(void *pDest, const void *pSrc, unsigned int uBytes)
{
    return memcpy(pDest, pSrc, uBytes);
}

// match: 0x00C627B0
inline void *Asura_Mem::SafeCopy(void *pDest, const void *pSrc, unsigned int uBytes)
{
    Check_SafeCopy(pDest, pSrc, uBytes);
    return Platform_SafeCopy(pDest, pSrc, uBytes);
}
