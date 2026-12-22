#pragma once

#include "Core/Asura_Platform_MemoryManagement.h"
#include "Core/Asura_Platform_MemoryManagement_GetReturnAddr.h"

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
    ASURA_NO_OF_MM_EVENTS = 10
};

class Asura_MemoryManagement_System {
public:
    Asura_MemoryManagement_System();
    static bool Checkpoint(int);
    static void SetCheckpointCallback(void (__cdecl *)(int));
    static void SetDumpFullInfoAtCheckpoint(bool);
    // match: 0x00CCF720
    static bool ShouldDumpFullInfoAtCheckpoint() { return s_bDumpFullInfoAtCheckpoint; }
    static void DumpMallocInfo(const char *, const char *, unsigned int);
    static void DumpMallocSummary(const char *, const char *);
    static void *Allocate(unsigned int, ASURA_MM_EVENT_ID, unsigned int, const char *, int, unsigned int, unsigned int);
    static void Deallocate(void *, ASURA_MM_EVENT_ID, const char *, int);
    static bool GetAllocInfo(void *, ASURA_MM_EVENT_ID *, unsigned int *, unsigned int *);
    static bool RegisterExternalAllocation(void *, const unsigned int, const unsigned int, const unsigned int, const char *, const int, const unsigned int, const unsigned int, const bool);
    static bool UnregisterExternalAllocation(void *, const char *, const int, const unsigned int, void **, unsigned int *, const bool);
    static void SetIgnoreNewAndDeleteTypeMismatch(bool);
    static void SetMultithreadingEnabled(bool);
    static bool GetMultithreadingEnabled();
    static void SetMaxMemToAllocate(unsigned int);
    static unsigned int GetMaxMemToAllocate();
    static unsigned int GetTotalMemAllocated();
    static unsigned int GetTotalMemoryAllocations();
    static unsigned int GetTotalMemoryDeallocations();
    static void Platform_Initialise();
    static void Platform_Lock();
    static void Platform_Unlock();
    static void Platform_Shutdown();
    static const unsigned char ucFillValueAllocate;
    static const unsigned int uiFillValueAllocate;
    static const unsigned char ucFillValueFree;
    static const unsigned int uiFillValueFree;
    static void Platform_FillMem(void *, unsigned int, ASURA_MM_EVENT_ID, unsigned int, void *, unsigned int);
    static void CheckMallocGuardBytes();
    static void Platform_PostDeallocate();
    static void BeginMallocDump(const char *);
    static void AddMallocDumpLine(const char *, unsigned int);
    static void EndMallocDump();
    static void FlushMallocDump();
    static void SetReportMemoryLeaksOnShutdown(bool);
    static const char *GetDefaultMallocDumpPath();
    static const char *GetMemoryLeakFilename();
    static bool IsInsideAlloc();
    static bool s_bMemoryLeak;
private:
    static bool s_bDumpFullInfoAtCheckpoint;
    static void (__cdecl *s_pfnCheckpointCallback)(int);
    static bool s_bMultithreadingEnabled;
};

class Asura_MemoryUtility {
public:
    static void Initialise();
    static void Shutdown();
    static void *Allocate(unsigned int);
    static void Deallocate(void *);
protected:
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void *Platform_PreAllocate(unsigned int);
    static void *Platform_PostAllocate(void *);
    static bool Platform_PreDeallocate(void *);
    static void Platform_PostDeallocate(void *);
private:
    Asura_MemoryUtility();
};

// addr: 0x00CCB970
void *__cdecl operator new(unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr);
void *__cdecl operator new[](unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr);
// addr: 0x00CCBBF0
void __cdecl operator delete(void *pMem, const char *szFile, int iLine, unsigned int uReturnAddr);
void __cdecl operator delete[](void *pMem, const char *szFile, int iLine, unsigned int uReturnAddr);

enum ASURA_ALIGN_ID {
    ASURA_ALIGN_2_BYTE = 2,
    ASURA_ALIGN_16_BIT = 2,
    ASURA_ALIGN_4_BYTE = 4,
    ASURA_ALIGN_32_BIT = 4,
    ASURA_ALIGN_WORD = 4,
    ASURA_ALIGN_8_BYTE = 8,
    ASURA_ALIGN_64_BIT = 8,
    ASURA_ALIGN_16_BYTE = 16,
    ASURA_ALIGN_128_BIT = 16,
    ASURA_ALIGN_QUADWORD = 16,
    ASURA_ALIGN_32_BYTE = 32,
    ASURA_ALIGN_64_BYTE = 64,
    ASURA_ALIGN_128_BYTE = 128,
    ASURA_ALIGN_256_BYTE = 256,
    ASURA_ALIGN_512_BYTE = 512,
    ASURA_ALIGN_1024_BYTE = 1024,
    ASURA_ALIGN_2048_BYTE = 2048,
    ASURA_ALIGN_4096_BYTE = 4096,
    ASURA_ALIGN_8192_BYTE = 8192,
    ASURA_ALIGN_16384_BYTE = 16384,
    ASURA_ALIGN_32768_BYTE = 32768,
};

// match: 0x00C676E0
inline void *__cdecl Asura_Allocate(unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr)
{
    const unsigned int uPlatformFlags = 0u;
    const unsigned int uAlignment = 0u;
    return Asura_MemoryManagement_System::Allocate(uNumBytes, ASURA_ALLOC, uPlatformFlags, szFile, iLine, uAlignment, uReturnAddr);
}
// match: 0x00C67760
inline void __cdecl Asura_Deallocate(void *pMem, const char *szFile, int iLine)
{
    Asura_MemoryManagement_System::Deallocate(pMem, ASURA_DEALLOC, szFile, iLine);
}
extern "C" {
void *__cdecl Asura_C_Allocate(unsigned int uNumBytes, unsigned int uAlignment, const char *szFile, int iLine, unsigned int uReturnAddr);
void __cdecl Asura_C_Deallocate(void *pMem, const char *szFile, int iLine);
void *__cdecl Asura_C_UtilityAllocate(unsigned int uNumBytes);
void __cdecl Asura_C_UtilityDeallocate(void *pMem);
}

// match: 0x00B4F530
inline void *__cdecl Asura_AllocateAlign(unsigned int uNumBytes, ASURA_ALIGN_ID eAlignment, const char *szFile, int iLine, unsigned int uReturnAddr)
{
    const unsigned int uPlatformFlags = 0;

    return Asura_MemoryManagement_System::Allocate(uNumBytes, ASURA_NEWALIGN, eAlignment, szFile, iLine, uPlatformFlags, uReturnAddr);
}

// match: 0x00B4F5A0
inline void __cdecl Asura_DeallocateAlign(void *pMem, const char *szFile, int iLine)
{
    Asura_MemoryManagement_System::Deallocate(pMem, ASURA_DELETEALIGN, szFile, iLine);
}

#include "Core/Asura_MemoryManagement_DebugOn.h"
