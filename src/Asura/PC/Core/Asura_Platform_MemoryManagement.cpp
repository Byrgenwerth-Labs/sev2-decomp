#include "Core/Asura_Windows.h"

// data: 0x01E5F7D8
static CRITICAL_SECTION MemoryManager;

// data: 0x01E5F7F3
static Asura_MemoryManagement_System g_xMemManagementInitialiserObj;












































// match: 0x013ED650
// Asura_MemoryManagement_System::Platform_Initialise
void Asura_MemoryManagement_System::Platform_Initialise()
{
    InitializeCriticalSection(&MemoryManager);
}
// match: 0x013ED6B0
void Asura_MemoryManagement_System::Platform_Lock()
{
    EnterCriticalSection(&MemoryManager);
}
// match: 0x013ED710
void Asura_MemoryManagement_System::Platform_Unlock()
{
    LeaveCriticalSection(&MemoryManager);
}
// match: 0x013ED770
void Asura_MemoryManagement_System::Platform_Shutdown()
{
    DeleteCriticalSection(&MemoryManager);

    if (s_bMemoryLeak && !AsuraAssert_GetIgnoreAll())
    {
        bool bFileTransmitted = false;
        {
            char acParams[1024];
            if (!bFileTransmitted) {

                Asura_PrintfToBfr(acParams, "\"%s%s\"", 1024, true, GetDefaultMallocDumpPath(), GetMemoryLeakFilename());
                Asura_Windows::LaunchProcess("notepad.exe", acParams, 0, NULL);
            }
        }
        if (!bFileTransmitted)
        {
            Asura_Windows::LaunchProcess("msg.exe", " * \"ASURA MEMORY MANAGER DETECTED MEMORY LEAKS - PLEASE SEE LOGFILE\"", 0, NULL);
        }
    }
}

























































// match: 0x013ED8C0
// Asura_MemoryManagement_System::Platform_FillMem
void Asura_MemoryManagement_System::Platform_FillMem(void *pMem, unsigned int uNumBytes, ASURA_MM_EVENT_ID eEventID, unsigned int uAlignment, void *pReportedAddr, unsigned int uReportedSize)
{
    if (uAlignment)
    {
        ASURA_ASSERT(pReportedAddr != NULL, "");
        ASURA_ASSERT(uReportedSize > 0, "");
    }

    unsigned char ucFill;
    switch (eEventID)
    {
        case ASURA_NEW:
        case ASURA_NEWALIGN:
        case ASURA_NEWARRAY:
        case ASURA_ALLOC:
            ucFill = ucFillValueAllocate;
            break;

        case ASURA_DELETE:
        case ASURA_DELETEALIGN:
        case ASURA_DELETEARRAY:
        case ASURA_DEALLOC:
            ucFill = ucFillValueFree;
            break;

        default:
            ASURA_ASSERT(false, "Invalid memory manager event ID.");
            return;
    }

    unsigned char *pucOut = static_cast<unsigned char *>(pMem);
    while (uNumBytes--)
    {
        *pucOut++ = ucFill;
    }
}



// match: 0x013EDAD0
// Asura_MemoryManagement_System::Platform_PostDeallocate
void Asura_MemoryManagement_System::Platform_PostDeallocate()
{
}
































// match: 0x013EDB00
// Asura_MemoryUtility::Platform_Initialise
void Asura_MemoryUtility::Platform_Initialise()
{
}
// match: 0x013EDB30
void Asura_MemoryUtility::Platform_Shutdown()
{
}
// match: 0x013EDB60
void *Asura_MemoryUtility::Platform_PreAllocate(unsigned int uNumBytes)
{
    return NULL;
}
// match: 0x013EDB90
void *Asura_MemoryUtility::Platform_PostAllocate(void *pMem)
{
    return pMem;
}
// match: 0x013EDBD0
bool Asura_MemoryUtility::Platform_PreDeallocate(void *pMem)
{
    return false;
}
// match: 0x013EDC00
void Asura_MemoryUtility::Platform_PostDeallocate(void *pMem)
{
}
