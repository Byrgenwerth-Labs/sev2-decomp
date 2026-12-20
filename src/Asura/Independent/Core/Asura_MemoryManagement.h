#pragma once

#include "Core/Asura_Platform_MemoryManagement.h"
#include "Core/Asura_Platform_MemoryManagement_GetReturnAddr.h"

// addr: 0x00CCB970
void *__cdecl operator new(unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr);
void *__cdecl operator new[](unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr);
// addr: 0x00CCBBF0
void __cdecl operator delete(void *pMem, const char *szFile, int iLine, unsigned int uReturnAddr);
void __cdecl operator delete[](void *pMem, const char *szFile, int iLine, unsigned int uReturnAddr);

enum ASURA_MM_EVENT_ID {
    ASURA_NEW = 0,
    ASURA_NEWALIGN = 1,
    ASURA_NEWARRAY = 2,
    ASURA_ALLOC = 3,
    ASURA_REGISTER_EXTERNAL_ALLOC = 4,
    ASURA_DELETE = 5,
    ASURA_DELETEALIGN = 6,
    ASURA_DELETEARRAY = 7,
    ASURA_DEALLOC = 8,
    ASURA_UNREGISTER_EXTERNAL_ALLOC = 9,
    ASURA_NO_OF_MM_EVENTS = 10,
};

class Asura_MemoryManagement_System {
public:
    static void *Allocate(unsigned int uNumBytes, ASURA_MM_EVENT_ID eEventID, unsigned int uAlignment, const char *szFile, int iLine, unsigned int uPlatformFlags, unsigned int uReturnAddr);
    static void Deallocate(void *pMem, ASURA_MM_EVENT_ID eEventID, const char *szFile, int iLine);
};

// match: 0x00C676E0
inline void *Asura_Allocate(unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr)
{
    const unsigned int uPlatformFlags = 0;
    const unsigned int uAlignment = 0;
    return Asura_MemoryManagement_System::Allocate(uNumBytes, ASURA_ALLOC, uAlignment, szFile, iLine, uPlatformFlags, uReturnAddr);
}

// match: 0x00C67760
inline void Asura_Deallocate(void *pMem, const char *szFile, int iLine)
{
    Asura_MemoryManagement_System::Deallocate(pMem, ASURA_DEALLOC, szFile, iLine);
}

#include "Core/Asura_MemoryManagement_DebugOn.h"
