#include "Core/Asura_MemoryManagement_DebugOff.h"
#include "Core/Asura_MemoryManagement.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Maths.h"
#include "Core/Memory/Asura_Mem.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_Assert.h"
#include "Debugging/Asura_Logfile.h"
#include <new>
#include <stdlib.h>
#include <string.h>

class Asura_MemoryManagement_Core;
// data: 0x01936E54
const unsigned char Asura_MemoryManagement_System::ucFillValueAllocate = 0xCD;
// data: 0x01936E55
const unsigned char Asura_MemoryManagement_System::ucFillValueFree = 0xDD;
// data: 0x01936E58
const unsigned int Asura_MemoryManagement_System::uiFillValueAllocate = 0xCDCDCDCDu;
// data: 0x01936E5C
const unsigned int Asura_MemoryManagement_System::uiFillValueFree = 0xDDDDDDDDu;
// data: 0x01A2CD5C
static const char *MEMORYLOGFILE = "Logfiles\\Memory.txt";
// data: 0x01A2CD60
static const char *szMEMORY_LEAK_FILE = "Memleaks.txt";
// data: 0x01A2CD64
static const char *MALLOC_DUMP_DEFAULT_PATH = "Logfiles\\";
// data: 0x01A2CD68
static const char *MALLOC_INFO_DUMP_DEFAULT_FILE = "MallocInfo.txt";
// data: 0x01A2CD6C
static const char *MALLOC_SUMMARY_DUMP_DEFAULT_FILE = "MallocSummary.txt";
// data: 0x01A2CD70
static const char *szUNKNOWN_FILE = "<unknown>";
// data: 0x01A2CD74
bool Asura_MemoryManagement_System::s_bMultithreadingEnabled = true;
// data: 0x01A2CD75
static bool g_bReportMemoryLeaksOnShutdown = true;
// data: 0x01A48A50
static char g_szMallocDumpOutputBfr[1048576];
// data: 0x01B48A51
static bool dbg_bLogExternalAllocs = false;
// data: 0x01B48A52
static bool dbg_bLogAllMemAllocs = false;
// data: 0x01B48A53
static bool dbg_bLogAllMemDeallocs = false;
// data: 0x01B48A54
static Asura_MemoryManagement_Core *g_pxMMCore = NULL;
// data: 0x01B48A58
static unsigned int dbg_uMinAllocSizeToReport = 0u;
// data: 0x01B48A5C
static unsigned int dbg_uMinDeallocSizeToReport = 0u;
// data: 0x01B48A60
static bool g_bClearedMemoryLogfile = false;
// data: 0x01B48A61
static bool g_bCommandConsoleDataInitialised = false;
// data: 0x01B48A62
bool Asura_MemoryManagement_System::s_bMemoryLeak = false;
// data: 0x01B48A63
bool Asura_MemoryManagement_System::s_bDumpFullInfoAtCheckpoint = false;
// data: 0x01B48A64
void (__cdecl *Asura_MemoryManagement_System::s_pfnCheckpointCallback)(int) = NULL;
// data: 0x01B48A68
static bool g_bIgnoreNewAndDeleteTypeMismatch = false;
// data: 0x01B48A69
static bool g_bMallocDumpFileNeedsClearing = false;
// data: 0x01B48A6C
static unsigned int g_uMaxMemToAllocate = 0u;
// data: 0x01B48A70
static const char *g_szMallocDumpFilename = NULL;
// data: 0x01B48A74
static unsigned int g_uMallocDumpOutputBfrLenUsed = 0u;
// data: 0x01B48A7A
static bool dbg_bDumpMallocInfoWhenOutOfMemory = false;
// data: 0x01B48A7B
static bool g_bInsideAllocate = false;
// data: 0x01B48A8C
static char *g_szMallocDumpLineBfr = NULL;
// data: 0x01B48A91
static bool dbg_bIncludeDifferentSizesInMallocSummary = false;

static void ClearMemoryLogfileIfNecessary();
#define ASURA_MM_STATE_NUM_TYPES 5



// match: 0x00CCB4A0
void *ASURA_MM_GET_MEM(unsigned int N)
{
    void *pMemory = _aligned_malloc(N, 16);
    ASURA_ASSERTF(NULL != pMemory, "Cannot allocate %d bytes of memory", N);
    return pMemory;
}













































class Asura_MemoryNode {
public:
    void *m_pActualAddress;
    unsigned int m_uActualSize;
    const char *m_szFilename;
    unsigned int m_uAlignShift : 5;
    unsigned int m_uAllocationType : 3;
    unsigned int m_uLine : 13;
    unsigned int m_uFrameNum : 10;
    unsigned int m_uRegisterForCheckpoint : 1;
    unsigned int m_uPlatformFlags;
    Asura_MemoryNode *m_pxNextNode;
    // match: 0x00CCD630
    void *GetReportedAddress() const
    {
        unsigned int uReportedAddress = reinterpret_cast<unsigned int>(m_pActualAddress); // RULE-EXCEPTION: R4, pointer alignment arithmetic
        if (m_uAlignShift != 0) {
            unsigned int uAlignment = (1 << m_uAlignShift) & 0xFFFFFFFE;
            unsigned int uOffset = (uAlignment - uReportedAddress) & (uAlignment - 1);
            uReportedAddress += uOffset;
        }
        return reinterpret_cast<void *>(uReportedAddress); // RULE-EXCEPTION: R4, pointer alignment arithmetic
    }






    // match: 0x00CCE820
    unsigned int GetReportedSize() const
    {
        unsigned int uExtraBytes = (1 << m_uAlignShift) & 0xFFFFFFFE;
        return m_uActualSize - uExtraBytes;
    }



    // match: 0x00CCDF00
    void SetAlignmentShift(unsigned int uAlignmmentShift)
    {

        ASURA_ASSERT(uAlignmmentShift < ( 1 << 5 ), "Not enough bits in bit field to store alignment shift");
        m_uAlignShift = Asura_Maths::Min<unsigned int>(uAlignmmentShift, (1 << 5) - 1);
    }
    // match: 0x00CCDFF0
    void SetAllocationType(ASURA_MM_EVENT_ID eType)
    {

        ASURA_ASSERT(static_cast< u_int >( eType ) < ( 1 << 3 ), "Not enough bits in bit field to store allocation type");
        m_uAllocationType = Asura_Maths::Min<unsigned int>(eType, (1 << 3) - 1);
    }
    // match: 0x00CCE100
    void SetLine(int iLine)
    {
        m_uLine = Asura_Maths::Min<unsigned int>(iLine, (1 << 13) - 1);
    }

    // match: 0x00CCE1B0
    void SetFrameNum(unsigned int uFrameNumber)
    {
        m_uFrameNum = Asura_Maths::Min<unsigned int>(uFrameNumber, (1 << 10) - 1);
    }

    // match: 0x00CCE250
    void SetRegisterForCheckpoint(const bool bRegisterForCheckpoint)
    {
        m_uRegisterForCheckpoint = bRegisterForCheckpoint ? 1u : 0u;
    }
};






























class Asura_MemoryNodeMempool_Node {
    friend class Asura_MemoryNodeMempool;
private:
    unsigned char *m_pucMemoryPool;
    unsigned char *m_pucNextFreeElement;
    unsigned int m_uNumberOfAllocatedBlocks;
    Asura_MemoryNodeMempool_Node *m_pxNextNode;



    // match: 0x00CCD410
    void *Allocate()
    {
        if (m_pucNextFreeElement == NULL) {
            return NULL;
        }
        void *pMem = m_pucNextFreeElement;
        Asura_Mem::Copy(&m_pucNextFreeElement, pMem, 4u);
        m_uNumberOfAllocatedBlocks = m_uNumberOfAllocatedBlocks + 1;
        return pMem;
    }

    // match: 0x00CCDBA0
    void Deallocate(void *pMem)
    {
        Asura_Mem::Copy(pMem, &m_pucNextFreeElement, 4u);
        m_pucNextFreeElement = static_cast<unsigned char *>(pMem);
        m_uNumberOfAllocatedBlocks = m_uNumberOfAllocatedBlocks - 1;
    }

    // match: 0x00CCB660
    void Reset(unsigned int uNumElementsPerPool, unsigned int uElementSize)
    {
        m_pucNextFreeElement = m_pucMemoryPool;
        for (unsigned int u = 0u; u < uNumElementsPerPool - 1; ++u) {
            void *pNode = u * uElementSize + m_pucMemoryPool;
            unsigned char *pucNextNode = (u + 1) * uElementSize + m_pucMemoryPool;
            Asura_Mem::Copy(pNode, &pucNextNode, 4u);
        }
        unsigned char *pucNULL = NULL;
        Asura_Mem::Copy((uNumElementsPerPool - 1) * uElementSize + m_pucMemoryPool, &pucNULL, 4u);
    }













    // match: 0x00CCB580
    static Asura_MemoryNodeMempool_Node *Create(unsigned int uNumElementsPerPool, unsigned int uElementSize)
    {
        Asura_MemoryNodeMempool_Node *pxNode = static_cast<Asura_MemoryNodeMempool_Node *>(Asura_MemoryUtility::Allocate(16u));
        if (pxNode == NULL) {
            return NULL;
        }
        pxNode->m_uNumberOfAllocatedBlocks = 0u;
        pxNode->m_pucMemoryPool = NULL;
        pxNode->m_pxNextNode = NULL;
        pxNode->m_pucNextFreeElement = NULL;
        pxNode->m_pucMemoryPool = static_cast<unsigned char *>(Asura_MemoryUtility::Allocate(uNumElementsPerPool * uElementSize));
        if (pxNode->m_pucMemoryPool == NULL) {
            Asura_MemoryUtility::Deallocate(pxNode);
            return NULL;
        }
        pxNode->Reset(uNumElementsPerPool, uElementSize);
        return pxNode;
    }










    // match: 0x00CCB7A0
    static void Destroy(Asura_MemoryNodeMempool_Node *pxNode)
    {
        if (pxNode == NULL) {
            return;
        }
        Asura_MemoryUtility::Deallocate(pxNode->m_pucMemoryPool);
        Asura_MemoryNodeMempool_Node::Destroy(pxNode->m_pxNextNode);
        Asura_MemoryUtility::Deallocate(pxNode);
    }
};












class Asura_MemoryNodeMempool {
public:
    // match: 0x00CCCE60
    void Initialise(unsigned int uNumElementsPerPool, unsigned int uElementSize)
    {

        ASURA_ASSERT(uElementSize >= sizeof(u_char*), "Elements are too small.");
        m_pxHeadOfPoolList = NULL;
        m_uNumElementsPerPool = uNumElementsPerPool;
        m_uElementSize = uElementSize;
    }


    // match: 0x00CCD140
    void Shutdown()
    {
        Asura_MemoryNodeMempool_Node::Destroy(m_pxHeadOfPoolList);
    }
    // match: 0x00CCD360
    void *Allocate()
    {
        Asura_MemoryNodeMempool_Node *pxNode = m_pxHeadOfPoolList;
        while (pxNode != NULL) {
            void *pMem = pxNode->Allocate();
            if (pMem != NULL) {
                return pMem;
            }
            pxNode = pxNode->m_pxNextNode;
        }
        if (AddANewPool()) {
            return m_pxHeadOfPoolList->Allocate();
        } else {
            return NULL;
        }
    }



























    // match: 0x00CCD9C0
    // stop: relocation CRC only (0 bytes diff; ucIgnore scope)
    void Deallocate(void *pMem)
    {
        Asura_MemoryNodeMempool_Node *pxNode = m_pxHeadOfPoolList;
        Asura_MemoryNodeMempool_Node **ppxPrevious = &m_pxHeadOfPoolList;
        unsigned int uPoolSize = m_uElementSize * m_uNumElementsPerPool;
        while (pxNode != NULL) {
            if (pMem >= pxNode->m_pucMemoryPool && pMem < pxNode->m_pucMemoryPool + uPoolSize) {
                unsigned int uOffset = static_cast<unsigned char *>(pMem) - pxNode->m_pucMemoryPool;






                ASURA_ASSERT((uOffset / m_uElementSize) * m_uElementSize == uOffset, "Pointer not on element boundary!");
                pxNode->Deallocate(pMem);
                if (pxNode->m_uNumberOfAllocatedBlocks == 0u) {
                    *ppxPrevious = pxNode->m_pxNextNode;
                    pxNode->m_pxNextNode = NULL;
                    Asura_MemoryNodeMempool_Node::Destroy(pxNode);
                }
                return;
            }
            ppxPrevious = &pxNode->m_pxNextNode;
            pxNode = pxNode->m_pxNextNode;
        }









        ASURA_ASSERT(false, "Element not found in memory pool!");
    }
    void Reset();
    void ForceReset();
    bool IsEmpty() const;
    bool AllocatedThisMemory(const void *const) const;
private:



















































    // match: 0x00CCD4B0
    bool AddANewPool()
    {
        Asura_MemoryNodeMempool_Node *pxNode = Asura_MemoryNodeMempool_Node::Create(m_uNumElementsPerPool, m_uElementSize);
        if (pxNode == NULL) {



            ASURA_ASSERT(false, "Out of memory!");
            return false;
        }
        pxNode->m_pxNextNode = m_pxHeadOfPoolList;
        m_pxHeadOfPoolList = pxNode;
        return true;
    }
    Asura_MemoryNodeMempool_Node *m_pxHeadOfPoolList;
    unsigned int m_uNumElementsPerPool;
    unsigned int m_uElementSize;
};
struct Asura_MemoryManagement_Core_State {
    unsigned int m_uSizeOfCheckpointAllocations;
    unsigned int m_uNumberOfCheckpointAllocations;
};
struct DumpMallocSummaryNode {
    const char *m_szFilename;
    unsigned int m_uLine;
    unsigned int m_uPlatformFlags;
    unsigned int m_uNumAllocations;
    unsigned int m_uTotalActualSize;
    unsigned int m_uTotalReportedSize;
};
class Asura_MemoryManagement_Core {
public:
    void Initialise();
    void Shutdown();
    void DumpMallocInfo(const char *, const char *, unsigned int);
    void DumpMallocSummary(const char *, const char *);
    void *Allocate(unsigned int, ASURA_MM_EVENT_ID, unsigned int, const char *, int, unsigned int, unsigned int);
    void Deallocate(void *, ASURA_MM_EVENT_ID, const char *, int);
    bool GetAllocInfo(void *, ASURA_MM_EVENT_ID *, unsigned int *, unsigned int *);
private:
    bool RegisterAllocation(void *, const unsigned int, const unsigned int, const ASURA_MM_EVENT_ID, const unsigned int, const char *, const int, const unsigned int, const unsigned int, const char *, const bool);
public:
    bool RegisterAllocation(void *, const unsigned int, const unsigned int, const unsigned int, const char *, const int, const unsigned int, const unsigned int, const char *, const bool);
private:
    bool UnregisterAllocation(void *, const ASURA_MM_EVENT_ID, const char *, const int, const unsigned int, void **, unsigned int *, const char *, const bool);
public:
    bool UnregisterAllocation(void *, const char *, const int, const unsigned int, void **, unsigned int *, const char *, const bool);
    bool Checkpoint(int);
    unsigned int GetTotalCurrentlyAlloced() const;
    unsigned int GetTotalAllocations() const;
    unsigned int GetTotalDeallocations() const;
private:
    const char *GetExtraNodeInfo(const Asura_MemoryNode *);
    Asura_MemoryNode *AcquireMemoryNode(void *, const unsigned int, const bool);
    void ReleaseMemoryNode(Asura_MemoryNode *, Asura_MemoryNode *, const bool);
    void InsertMemoryNode(Asura_MemoryNode *);
    Asura_MemoryNode *FindMemoryNode(void *, Asura_MemoryNode **);
    void FreeMemoryNodeMem(Asura_MemoryNode *);
    unsigned int GetHashIndex(void *) const;
    void DumpAllocationsInfo(const bool, const unsigned int);
    void DumpAllocationsSummary(const bool);
    Asura_MemoryNode *m_apxHashTable[32768];
    Asura_MemoryNodeMempool *m_pxMemoryNodePool;
    unsigned int m_uNumberOfActiveMemoryNodes;
    unsigned int m_uTotalMemoryInActiveMemoryNodes;
    unsigned int m_uNumberOfCheckpointMemoryNodes;
    unsigned int m_uTotalMemoryInCheckpointMemoryNodes;
    unsigned int m_uEventCount_New;
    unsigned int m_uEventCount_Delete;
    unsigned int m_uEventCount_NewArray;
    unsigned int m_uEventCount_DeleteArray;
    unsigned int m_uEventCount_NewAlign;
    unsigned int m_uEventCount_DeleteAlign;
    unsigned int m_uEventCount_Alloc;
    unsigned int m_uEventCount_Dealloc;
    unsigned int m_uEventCount_RegisterExternalAlloc;
    unsigned int m_uEventCount_UnregisterExternalAlloc;
    unsigned int m_uTotalMemoryAllocedOverall;
    unsigned int m_uTotalMemoryCurrentlyAlloced;
    unsigned int m_uPeakMemoryUsage;
    unsigned int m_uTotalMemoryAllocations;
    unsigned int m_uTotalMemoryDeallocations;
    unsigned int m_uCurrentMemoryAllocations;
    unsigned int m_uPeakMemoryAllocations;
    Asura_MemoryManagement_Core_State m_axPreviousStates[5];
    static bool ConsoleCmd_DumpMallocInfo(bool);
    static bool ConsoleCmd_DumpMallocSummary(bool);
public:
    bool bEnableMemoryManager;
};
// match: 0x00CCC0E0
// Asura_MemoryManagement_Core::RegisterAllocation
bool Asura_MemoryManagement_Core::RegisterAllocation(void *pMem, const unsigned int uNumBytes, const unsigned int uBytesToAllocate, const unsigned int uAlignment, const char *szFile, const int iLine, const unsigned int uPlatformFlags, const unsigned int uReturnAddr, const char *szExternalFunctionName, const bool bRegisterForCheckpoint)
{
    return RegisterAllocation(pMem, uNumBytes, uBytesToAllocate, ASURA_REGISTER_EXTERNAL_ALLOC, uAlignment, szFile, iLine, uPlatformFlags, uReturnAddr, szExternalFunctionName, bRegisterForCheckpoint);
}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::UnregisterAllocation is line 573, but line 571 is the first free one
// match: 0x00CCC230
// Asura_MemoryManagement_Core::UnregisterAllocation
bool Asura_MemoryManagement_Core::UnregisterAllocation(void *pMem, const char *szFile, const int iLine, const unsigned int uPlatformFlags, void **ppActualAddress, unsigned int *puActualSize, const char *szExternalFunctionName, const bool bRegisterForCheckpoint)
{
    return UnregisterAllocation(pMem, ASURA_UNREGISTER_EXTERNAL_ALLOC, szFile, iLine, uPlatformFlags, ppActualAddress, puActualSize, szExternalFunctionName, bRegisterForCheckpoint);
} // pdbx: the closing brace's line entry is line 575
// match: 0x00CCC410
// Asura_MemoryManagement_Core::GetTotalCurrentlyAlloced
unsigned int Asura_MemoryManagement_Core::GetTotalCurrentlyAlloced() const
{ return m_uTotalMemoryCurrentlyAlloced; }
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::GetTotalAllocations is line 583, but line 582 is the first free one
// match: 0x00CCC4C0
// Asura_MemoryManagement_Core::GetTotalAllocations
unsigned int Asura_MemoryManagement_Core::GetTotalAllocations() const
{ return m_uTotalMemoryAllocations; }
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::GetTotalDeallocations is line 584, but line 587 is the first free one
// match: 0x00CCC570
// Asura_MemoryManagement_Core::GetTotalDeallocations
unsigned int Asura_MemoryManagement_Core::GetTotalDeallocations() const
{ return m_uTotalMemoryDeallocations; }







// match: 0x00CCD6C0
// Asura_MemoryManagement_Core::GetHashIndex
unsigned int Asura_MemoryManagement_Core::GetHashIndex(void *pAddr) const
{
    return (reinterpret_cast<unsigned int>(pAddr) >> 4) & 32767; // RULE-EXCEPTION: R4, pointer hash index
}























































// match: 0x00CCEF20
static void ClearMemoryLogfileIfNecessary()
{
    if (!g_bClearedMemoryLogfile) {
        if (__Asura_Logfile_CanLogYet()) {
            __Asura_Logfile_Retail_Clear(MEMORYLOGFILE);
            g_bClearedMemoryLogfile = true;
        }
    }
} // pdbx: the closing brace's line entry is line 687

// match: 0x00CCB820
void ReleaseMemoryManager()
{
    if (g_pxMMCore != NULL) {

        g_pxMMCore->Shutdown();
        _aligned_free(g_pxMMCore);
        g_pxMMCore = NULL;
        Asura_MemoryManagement_System::Platform_Shutdown();

    }
}

// match: 0x00CCB8B0
void *operator new(unsigned int uNumBytes)
{
    return Asura_MemoryManagement_System::Allocate(uNumBytes, ASURA_NEW, 0u, NULL, 0, 0u, 0u);
}
// match: 0x00CCB910
void *operator new(unsigned int uNumBytes, const std::nothrow_t &__formal)
{
    return Asura_MemoryManagement_System::Allocate(uNumBytes, ASURA_NEW, 0u, NULL, 0, 0u, 0u);
}
// match: 0x00CCB970
void *operator new(unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr)
{
    unsigned int uPlatformFlags;
    unsigned int uAlignment;
    uPlatformFlags = 0u;
    uAlignment = 0u;
    return Asura_MemoryManagement_System::Allocate(uNumBytes, ASURA_NEW, 0u, szFile, iLine, 0u, uReturnAddr);
} // pdbx: the closing brace's line entry is line 733
// pdbx: overlap: the first line entry of operator new[] is line 736, but line 734 is the first free one
// match: 0x00CCB9F0
void *operator new[](unsigned int uNumBytes)
{
    return Asura_MemoryManagement_System::Allocate(uNumBytes, ASURA_NEWARRAY, 0u, NULL, 0, 0u, 0u);
} // pdbx: the closing brace's line entry is line 738
// pdbx: overlap: the first line entry of operator new[] is line 741, but line 740 is the first free one
// match: 0x00CCBA50
void *operator new[](unsigned int uNumBytes, const std::nothrow_t &__formal)
{
    return Asura_MemoryManagement_System::Allocate(uNumBytes, ASURA_NEWARRAY, 0u, NULL, 0, 0u, 0u);
} // pdbx: the closing brace's line entry is line 743
// pdbx: overlap: the first line entry of operator new[] is line 746, but line 746 is the first free one
// match: 0x00CCBAB0
void *operator new[](unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr)
{
    unsigned int uPlatformFlags;
    unsigned int uAlignment;
    uPlatformFlags = 0u;
    uAlignment = 0u;
    return Asura_MemoryManagement_System::Allocate(uNumBytes, ASURA_NEWARRAY, 0u, szFile, iLine, 0u, uReturnAddr);
} // pdbx: the closing brace's line entry is line 751
// pdbx: overlap: the first line entry of operator delete is line 754, but line 756 is the first free one
// match: 0x00CCBB30
void operator delete(void *pMem)
{
    Asura_MemoryManagement_System::Deallocate(pMem, ASURA_DELETE, NULL, 0);
} // pdbx: the closing brace's line entry is line 756
// pdbx: overlap: the first line entry of operator delete is line 759, but line 762 is the first free one
// match: 0x00CCBB90
void operator delete(void *pMem, const std::nothrow_t &__formal)
{
    Asura_MemoryManagement_System::Deallocate(pMem, ASURA_DELETE, NULL, 0);
} // pdbx: the closing brace's line entry is line 761
// pdbx: overlap: the first line entry of operator delete is line 764, but line 768 is the first free one
// match: 0x00CCBBF0
void operator delete(void *pMem, const char *szFile, int iLine, unsigned int uReturnAddr)
{
    Asura_MemoryManagement_System::Deallocate(pMem, ASURA_DELETE, szFile, iLine);
} // pdbx: the closing brace's line entry is line 766
// pdbx: overlap: the first line entry of operator delete[] is line 769, but line 774 is the first free one
// match: 0x00CCBC50
void operator delete[](void *pMem)
{
    Asura_MemoryManagement_System::Deallocate(pMem, ASURA_DELETEARRAY, NULL, 0);
} // pdbx: the closing brace's line entry is line 771
// pdbx: overlap: the first line entry of operator delete[] is line 774, but line 780 is the first free one
// match: 0x00CCBCB0
void operator delete[](void *pMem, const std::nothrow_t &__formal)
{
    Asura_MemoryManagement_System::Deallocate(pMem, ASURA_DELETEARRAY, NULL, 0);
} // pdbx: the closing brace's line entry is line 776
// pdbx: overlap: the first line entry of operator delete[] is line 779, but line 786 is the first free one
// match: 0x00CCBD10
void operator delete[](void *pMem, const char *szFile, int iLine, unsigned int uReturnAddr)
{
    Asura_MemoryManagement_System::Deallocate(pMem, ASURA_DELETEARRAY, szFile, iLine);
} // pdbx: the closing brace's line entry is line 781














// match: 0x00CCBD70
// Asura_MemoryManagement_System::Asura_MemoryManagement_System
Asura_MemoryManagement_System::Asura_MemoryManagement_System()
{
    if (g_pxMMCore != NULL) {



        return;
    }

    Asura_MemoryManagement_System::Platform_Initialise();

    g_pxMMCore = static_cast<Asura_MemoryManagement_Core *>(ASURA_MM_GET_MEM(sizeof(Asura_MemoryManagement_Core)));
    g_pxMMCore->Initialise();

    atexit(ReleaseMemoryManager);
}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::Allocate is line 827, but line 824 is the first free one
// match: 0x00CCBE10
// Asura_MemoryManagement_System::Allocate
void *Asura_MemoryManagement_System::Allocate(unsigned int uNumBytes, ASURA_MM_EVENT_ID eEventID, unsigned int uAlignment, const char *szFile, int iLine, unsigned int uPlatformFlags, unsigned int uReturnAddr)
{
    void *pMem;
    if (g_pxMMCore != NULL && g_pxMMCore->bEnableMemoryManager) {
        Asura_MemoryManagement_System::Platform_Lock();
        pMem = g_pxMMCore->Allocate(uNumBytes, eEventID, uAlignment, szFile, iLine, uPlatformFlags, uReturnAddr);
        Asura_MemoryManagement_System::Platform_Unlock();
        return pMem;
    } else {
        return ASURA_MM_GET_MEM(uNumBytes);
    }

}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::Deallocate is line 842, but line 839 is the first free one
// match: 0x00CCBED0
// Asura_MemoryManagement_System::Deallocate
void Asura_MemoryManagement_System::Deallocate(void *pMem, ASURA_MM_EVENT_ID eEventID, const char *szFile, int iLine)
{
    if (g_pxMMCore != NULL && g_pxMMCore->bEnableMemoryManager) {
        Asura_MemoryManagement_System::Platform_Lock();
        g_pxMMCore->Deallocate(pMem, eEventID, szFile, iLine);
        Asura_MemoryManagement_System::Platform_Unlock();
        return;
    }
    _aligned_free(pMem);

}
// match: 0x00CCBF80
// Asura_MemoryManagement_System::GetAllocInfo
bool Asura_MemoryManagement_System::GetAllocInfo(void *pMem, ASURA_MM_EVENT_ID *peEventID, unsigned int *puSize, unsigned int *puAlignment)
{
    bool bFound;
    if (g_pxMMCore != NULL && g_pxMMCore->bEnableMemoryManager) {
        Asura_MemoryManagement_System::Platform_Lock();
        bFound = g_pxMMCore->GetAllocInfo(pMem, peEventID, puSize, puAlignment);
        Asura_MemoryManagement_System::Platform_Unlock();
        return bFound;

    } else {

        return false;
    }

}
// match: 0x00CCC020
// Asura_MemoryManagement_System::RegisterExternalAllocation
bool Asura_MemoryManagement_System::RegisterExternalAllocation(void *pMem, const unsigned int uNumBytes, const unsigned int uBytesToAllocate, const unsigned int uAlignment, const char *szFile, const int iLine, const unsigned int uPlatformFlags, const unsigned int uReturnAddr, const bool bRegisterForCheckpoint)
{
    bool bSuccess;
    if (g_pxMMCore != NULL && g_pxMMCore->bEnableMemoryManager) {


        Asura_MemoryManagement_System::Platform_Lock();
        bSuccess = g_pxMMCore->RegisterAllocation(pMem, uNumBytes, uBytesToAllocate, uAlignment, szFile, iLine, uPlatformFlags, uReturnAddr, "RegisterExternalAllocation", bRegisterForCheckpoint);
        Asura_MemoryManagement_System::Platform_Unlock();

        return bSuccess;

    } else {

        return false;
    }

}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::UnregisterExternalAllocation is line 891, but line 888 is the first free one
// match: 0x00CCC170
// Asura_MemoryManagement_System::UnregisterExternalAllocation
bool Asura_MemoryManagement_System::UnregisterExternalAllocation(void *pMem, const char *szFile, const int iLine, const unsigned int uPlatformFlags, void **ppActualAddress, unsigned int *puActualSize, const bool bRegisterForCheckpoint)
{
    bool bSuccess;
    if (g_pxMMCore != NULL && g_pxMMCore->bEnableMemoryManager) {
        Asura_MemoryManagement_System::Platform_Lock();
        bSuccess = g_pxMMCore->UnregisterAllocation(pMem, szFile, iLine, uPlatformFlags, ppActualAddress, puActualSize, "UnregisterExternalAllocation", bRegisterForCheckpoint);
        Asura_MemoryManagement_System::Platform_Unlock();

        return bSuccess;

    } else {

        return false;
    }

}
// match: 0x00CCC2B0
// Asura_MemoryManagement_System::CheckMallocGuardBytes
void Asura_MemoryManagement_System::CheckMallocGuardBytes()
{



}
// match: 0x00CCC2E0
// Asura_MemoryManagement_System::SetIgnoreNewAndDeleteTypeMismatch
void Asura_MemoryManagement_System::SetIgnoreNewAndDeleteTypeMismatch(bool bIgnore)
{
    g_bIgnoreNewAndDeleteTypeMismatch = bIgnore;
}


// match: 0x00CCC320
// Asura_MemoryManagement_System::SetMaxMemToAllocate
void Asura_MemoryManagement_System::SetMaxMemToAllocate(unsigned int uMaxBytes)
{
    g_uMaxMemToAllocate = uMaxBytes;
}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::GetMaxMemToAllocate is line 931, but line 928 is the first free one
// match: 0x00CCC360
// Asura_MemoryManagement_System::GetMaxMemToAllocate
unsigned int Asura_MemoryManagement_System::GetMaxMemToAllocate()
{
    return g_uMaxMemToAllocate;
} // pdbx: the closing brace's line entry is line 933
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::GetTotalMemAllocated is line 937, but line 935 is the first free one
// match: 0x00CCC3A0
// Asura_MemoryManagement_System::GetTotalMemAllocated
unsigned int Asura_MemoryManagement_System::GetTotalMemAllocated()
{
    if (g_pxMMCore != NULL && g_pxMMCore->bEnableMemoryManager) {
        return g_pxMMCore->GetTotalCurrentlyAlloced();
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 943
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::GetTotalMemoryAllocations is line 947, but line 945 is the first free one
// match: 0x00CCC450
// Asura_MemoryManagement_System::GetTotalMemoryAllocations
unsigned int Asura_MemoryManagement_System::GetTotalMemoryAllocations()
{
    if (g_pxMMCore != NULL && g_pxMMCore->bEnableMemoryManager) {
        return g_pxMMCore->GetTotalAllocations();
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 953
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::GetTotalMemoryDeallocations is line 957, but line 955 is the first free one
// match: 0x00CCC500
// Asura_MemoryManagement_System::GetTotalMemoryDeallocations
unsigned int Asura_MemoryManagement_System::GetTotalMemoryDeallocations()
{
    if (g_pxMMCore != NULL && g_pxMMCore->bEnableMemoryManager) {
        return g_pxMMCore->GetTotalDeallocations();
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 963



// match: 0x00CCC5B0
extern "C" void *Asura_C_Allocate(unsigned int uNumBytes, unsigned int uAlignment, const char *szFile, int iLine, unsigned int uReturnAddr)
{
    unsigned int uPlatformFlags;
    uPlatformFlags = 0u;
    return Asura_MemoryManagement_System::Allocate(uNumBytes, ASURA_ALLOC, uAlignment, szFile, iLine, 0u, uReturnAddr);
}
// match: 0x00CCC620
extern "C" void Asura_C_Deallocate(void *pMem, const char *szFile, int iLine)
{
    Asura_MemoryManagement_System::Deallocate(pMem, ASURA_DEALLOC, szFile, iLine);
}


// match: 0x00CCC680
// Asura_MemoryManagement_System::Checkpoint
bool Asura_MemoryManagement_System::Checkpoint(int iState)
{
    // pdbx: partial lift (2 of 24 instructions unrecognised)
    bool bIsClean;
    bIsClean = true;
    if (g_pxMMCore != NULL && g_pxMMCore->bEnableMemoryManager) {
        Asura_MemoryManagement_System::Platform_Lock();
        bIsClean = g_pxMMCore->Checkpoint(iState);

        if (Asura_MemoryManagement_System::s_pfnCheckpointCallback != NULL) {
            Asura_MemoryManagement_System::s_pfnCheckpointCallback(iState);
        }
        Asura_MemoryManagement_System::Platform_Unlock();
    }

    return bIsClean;
}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::DumpMallocInfo is line 1006, but line 1003 is the first free one
// match: 0x00CCC730
// Asura_MemoryManagement_System::DumpMallocInfo
void Asura_MemoryManagement_System::DumpMallocInfo(const char *szFilenameNoPath, const char *szPath, unsigned int uFlags)
{
    if (g_pxMMCore != NULL && g_pxMMCore->bEnableMemoryManager) {
        Asura_MemoryManagement_System::Platform_Lock();
        g_pxMMCore->DumpMallocInfo(szFilenameNoPath, szPath, uFlags);

        Asura_MemoryManagement_System::Platform_Unlock();
    }
}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::DumpMallocSummary is line 1018, but line 1015 is the first free one
// match: 0x00CCC7C0
// Asura_MemoryManagement_System::DumpMallocSummary
void Asura_MemoryManagement_System::DumpMallocSummary(const char *szFilenameNoPath, const char *szPath)
{
    if (g_pxMMCore != NULL && g_pxMMCore->bEnableMemoryManager) {
        Asura_MemoryManagement_System::Platform_Lock();
        g_pxMMCore->DumpMallocSummary(szFilenameNoPath, szPath);

        Asura_MemoryManagement_System::Platform_Unlock();
    }
}









// match: 0x00CCC850
// Asura_MemoryManagement_System::BeginMallocDump
void Asura_MemoryManagement_System::BeginMallocDump(const char *szFilename)
{
    g_szMallocDumpFilename = szFilename;
    g_bMallocDumpFileNeedsClearing = true;
    g_uMallocDumpOutputBfrLenUsed = 0u;
}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::AddMallocDumpLine is line 1047, but line 1044 is the first free one
// match: 0x00CCC8A0
// Asura_MemoryManagement_System::AddMallocDumpLine
void Asura_MemoryManagement_System::AddMallocDumpLine(const char *szLine, unsigned int uLen)
{
    unsigned int uCharsToCopy;
    if (g_uMallocDumpOutputBfrLenUsed + uLen >= 0x100000) {
        Asura_MemoryManagement_System::FlushMallocDump();
    }
    uCharsToCopy = Asura_Maths::Min<unsigned int>(uLen + 1, 0x100000 - g_uMallocDumpOutputBfrLenUsed);
    Asura_Mem::Copy(g_uMallocDumpOutputBfrLenUsed + g_szMallocDumpOutputBfr, szLine, uCharsToCopy);
    g_uMallocDumpOutputBfrLenUsed += uCharsToCopy - 1;
} // pdbx: the closing brace's line entry is line 1057
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::EndMallocDump is line 1060, but line 1059 is the first free one
// match: 0x00CCC980
// Asura_MemoryManagement_System::EndMallocDump
void Asura_MemoryManagement_System::EndMallocDump()
{
    Asura_MemoryManagement_System::FlushMallocDump();
} // pdbx: the closing brace's line entry is line 1062
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::FlushMallocDump is line 1065, but line 1066 is the first free one
// match: 0x00CCC9D0
// Asura_MemoryManagement_System::FlushMallocDump
void Asura_MemoryManagement_System::FlushMallocDump()
{
    if (g_bMallocDumpFileNeedsClearing) {
        __Asura_Logfile_Retail_Clear(g_szMallocDumpFilename);
        g_bMallocDumpFileNeedsClearing = false;
    }
    if (g_uMallocDumpOutputBfrLenUsed != 0u) {
        __Asura_Logfile_Retail_PreFormatted(g_szMallocDumpFilename, g_szMallocDumpOutputBfr, g_uMallocDumpOutputBfrLenUsed);
        g_uMallocDumpOutputBfrLenUsed = 0u;
    }
} // pdbx: the closing brace's line entry is line 1077
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::SetReportMemoryLeaksOnShutdown is line 1081, but line 1080 is the first free one
// match: 0x00CCCA70
// Asura_MemoryManagement_System::SetReportMemoryLeaksOnShutdown
void Asura_MemoryManagement_System::SetReportMemoryLeaksOnShutdown(bool bEnable)
{
    g_bReportMemoryLeaksOnShutdown = bEnable;
} // pdbx: the closing brace's line entry is line 1083
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::ConsoleCmd_DumpMallocSummary is line 1087, but line 1087 is the first free one
// match: 0x00CCCAB0
// Asura_MemoryManagement_Core::ConsoleCmd_DumpMallocSummary
bool Asura_MemoryManagement_Core::ConsoleCmd_DumpMallocSummary(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Dumps a log-file containing the state of memory currently allocated by file and line");
        return true;
    } else {
        if (g_pxMMCore != NULL && g_pxMMCore->bEnableMemoryManager) {
            g_pxMMCore->DumpMallocSummary(NULL, NULL);
        }
        return true;
    }
}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::ConsoleCmd_DumpMallocInfo is line 1104, but line 1101 is the first free one
// match: 0x00CCCB50
// Asura_MemoryManagement_Core::ConsoleCmd_DumpMallocInfo
bool Asura_MemoryManagement_Core::ConsoleCmd_DumpMallocInfo(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Dumps a log-file containing the full state of memory currently allocated");
        return true;
    } else {
        if (g_pxMMCore != NULL && g_pxMMCore->bEnableMemoryManager) {

            g_pxMMCore->DumpMallocInfo(NULL, NULL, 1181u);
        }
        return true;
    }
}
// match: 0x00CCCBF0
// Asura_MemoryManagement_Core::Initialise
void Asura_MemoryManagement_Core::Initialise()
{
    // pdbx: partial lift (1 of 81 instructions unrecognised)
    int i;
    int iState;
    m_uEventCount_New = 0u;
    m_uEventCount_Delete = 0u;
    m_uEventCount_NewArray = 0u;
    m_uEventCount_DeleteArray = 0u;
    m_uEventCount_NewAlign = 0u;
    m_uEventCount_DeleteAlign = 0u;
    m_uEventCount_Alloc = 0u;
    m_uEventCount_Dealloc = 0u;
    m_uEventCount_RegisterExternalAlloc = 0u;
    m_uEventCount_UnregisterExternalAlloc = 0u;
    m_uTotalMemoryAllocedOverall = 0u;
    m_uTotalMemoryCurrentlyAlloced = 0u;
    m_uPeakMemoryUsage = 0u;
    m_uTotalMemoryAllocations = 0u;
    m_uTotalMemoryDeallocations = 0u;
    m_uCurrentMemoryAllocations = 0u;
    m_uPeakMemoryAllocations = 0u;
    m_uNumberOfActiveMemoryNodes = 0u;
    m_uTotalMemoryInActiveMemoryNodes = 0u;

    m_uNumberOfCheckpointMemoryNodes = 0u;
    m_uTotalMemoryInCheckpointMemoryNodes = 0u;

    i = 0;
    for (; i < 32768; i = i + 1) {
        m_apxHashTable[i] = NULL;
    }

    iState = 0;
    for (; iState < 5; iState = iState + 1) {
        m_axPreviousStates[iState].m_uNumberOfCheckpointAllocations = 0xFFFFFFFFu;
        m_axPreviousStates[iState].m_uSizeOfCheckpointAllocations = 0xFFFFFFFFu;
    }

    Asura_MemoryUtility::Initialise();



    m_pxMemoryNodePool = static_cast<Asura_MemoryNodeMempool *>(Asura_MemoryUtility::Allocate(12u));
    m_pxMemoryNodePool->Initialise(8192u, 24u);


    bEnableMemoryManager = true;

    g_bClearedMemoryLogfile = false;
}

// match: 0x00CCCF20
// Asura_MemoryManagement_Core::Shutdown
void Asura_MemoryManagement_Core::Shutdown()
{
    bool bAnyMemLeaks;
    bEnableMemoryManager = false;
    bAnyMemLeaks = false;
    for (int i = 0; i < 32768; i = i + 1) {
        if (m_apxHashTable[i] != NULL) {

            bAnyMemLeaks = true;
            break;
        }
    }


    if (bAnyMemLeaks && g_bReportMemoryLeaksOnShutdown) {

        DumpMallocInfo(szMEMORY_LEAK_FILE, NULL, 2013u);
    }








    for (int i = 0; i < 32768; i = i + 1) {
        while (m_apxHashTable[i] != NULL) {

            Asura_MemoryNode *pxNode = m_apxHashTable[i];
            m_apxHashTable[i] = pxNode->m_pxNextNode;
            FreeMemoryNodeMem(pxNode);
        }
    }



    if (m_pxMemoryNodePool != NULL) {

        m_pxMemoryNodePool->Shutdown();
        Asura_MemoryUtility::Deallocate(m_pxMemoryNodePool);
        m_pxMemoryNodePool = NULL;
    }


    Asura_MemoryUtility::Shutdown();

    if (bAnyMemLeaks && g_bReportMemoryLeaksOnShutdown) {

        Asura_MemoryManagement_System::s_bMemoryLeak = true;







        ASURA_ASSERT(0, "ASURA MEMORY MANAGER DETECTED MEMORY LEAKS - PLEASE SEE LOGFILE");







        __Asura_OutputToDebugger("\n***************************************************************\nASURA MEMORY MANAGER DETECTED MEMORY LEAKS - PLEASE SEE LOGFILE\n***************************************************************\n\n");










        return;
    }
    __Asura_OutputToDebugger("Asura MemoryManagement Shutdown - no leaks detected\n");

}

// match: 0x00CCD1A0
// Asura_MemoryManagement_Core::AcquireMemoryNode
Asura_MemoryNode *Asura_MemoryManagement_Core::AcquireMemoryNode(void *pActualAddress, const unsigned int uActualSize, const bool bRegisterForCheckpoint)
{
    Asura_MemoryNode *pxNode;
    m_uNumberOfActiveMemoryNodes = m_uNumberOfActiveMemoryNodes + 1;
    m_uTotalMemoryInActiveMemoryNodes = m_uTotalMemoryInActiveMemoryNodes + uActualSize;
    if (bRegisterForCheckpoint) {

        m_uNumberOfCheckpointMemoryNodes = m_uNumberOfCheckpointMemoryNodes + 1;
        m_uTotalMemoryInCheckpointMemoryNodes = m_uTotalMemoryInCheckpointMemoryNodes + uActualSize;
    }


    ASURA_ASSERT(m_pxMemoryNodePool, "node mempool was not created?");
    pxNode = static_cast<Asura_MemoryNode *>(m_pxMemoryNodePool->Allocate());




    if (pxNode == NULL) {

        ASURA_ASSERT(false, "failed to acquire memory node");
        return NULL;
    }

    pxNode->m_pActualAddress = pActualAddress;
    pxNode->m_uActualSize = uActualSize;
    return pxNode;
}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::InsertMemoryNode is line 1287, but line 1284 is the first free one
// match: 0x00CCD5A0
// Asura_MemoryManagement_Core::InsertMemoryNode
void Asura_MemoryManagement_Core::InsertMemoryNode(Asura_MemoryNode *pxNode)
{
    unsigned int uHashIndex;
    uHashIndex = GetHashIndex(pxNode->GetReportedAddress());
    pxNode->m_pxNextNode = m_apxHashTable[uHashIndex];
    m_apxHashTable[uHashIndex] = pxNode;
} // pdbx: the closing brace's line entry is line 1292
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::FindMemoryNode is line 1295, but line 1294 is the first free one
// match: 0x00CCD710
// Asura_MemoryManagement_Core::FindMemoryNode
Asura_MemoryNode *Asura_MemoryManagement_Core::FindMemoryNode(void *pMem, Asura_MemoryNode **ppxPrevNode)
{
    Asura_MemoryNode *pxNode;
    Asura_MemoryNode *pxPrevNode;
    pxNode = m_apxHashTable[GetHashIndex(pMem)];
    pxPrevNode = NULL;
    while (pxNode != NULL && pxNode->GetReportedAddress() != pMem) {
        pxPrevNode = pxNode;
        pxNode = pxNode->m_pxNextNode;
    }
    *ppxPrevNode = pxPrevNode;
    return pxNode;
} // pdbx: the closing brace's line entry is line 1307
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::ReleaseMemoryNode is line 1312, but line 1313 is the first free one
// match: 0x00CCD7C0
// Asura_MemoryManagement_Core::ReleaseMemoryNode
void Asura_MemoryManagement_Core::ReleaseMemoryNode(Asura_MemoryNode *pxNode, Asura_MemoryNode *pxPrevNode, const bool bRegisterForCheckpoint)
{
    unsigned int uHashIndex;
    if (pxNode != NULL) {


        if (pxPrevNode != NULL) {

            pxPrevNode->m_pxNextNode = pxNode->m_pxNextNode;

        } else {

            uHashIndex = GetHashIndex(pxNode->GetReportedAddress());
            m_apxHashTable[uHashIndex] = pxNode->m_pxNextNode;
        }

        m_uNumberOfActiveMemoryNodes = m_uNumberOfActiveMemoryNodes - 1;
        m_uTotalMemoryInActiveMemoryNodes = m_uTotalMemoryInActiveMemoryNodes - pxNode->m_uActualSize;

        if (bRegisterForCheckpoint) {

            m_uNumberOfCheckpointMemoryNodes = m_uNumberOfCheckpointMemoryNodes - 1;
            m_uTotalMemoryInCheckpointMemoryNodes = m_uTotalMemoryInCheckpointMemoryNodes - pxNode->m_uActualSize;
        }

        FreeMemoryNodeMem(pxNode);
    }
}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::FreeMemoryNodeMem is line 1347, but line 1344 is the first free one

// match: 0x00CCD8F0
// Asura_MemoryManagement_Core::FreeMemoryNodeMem
void Asura_MemoryManagement_Core::FreeMemoryNodeMem(Asura_MemoryNode *pxNode)
{

    ASURA_ASSERT(m_pxMemoryNodePool, "node mempool was not created?");
    m_pxMemoryNodePool->Deallocate(pxNode);


}

















// match: 0x00CCDC20
// stop: incomplete: partial lift
// Asura_MemoryManagement_Core::RegisterAllocation
bool Asura_MemoryManagement_Core::RegisterAllocation(void *pMem, const unsigned int uNumBytes, const unsigned int uBytesToAllocate, ASURA_MM_EVENT_ID eEventID, const unsigned int uAlignment, const char *szFile, const int iLine, const unsigned int uPlatformFlags, const unsigned int uReturnAddr, const char *szExternalFunctionName, const bool bRegisterForCheckpoint)
{
    // pdbx: partial lift (5 of 165 instructions unrecognised)
    Asura_MemoryNode *pxNode;
    unsigned int uAlignmentShift;
    unsigned int uMinSizeToReport;
    pxNode = AcquireMemoryNode(pMem, uBytesToAllocate, bRegisterForCheckpoint);
    if (pxNode == NULL) {
        ASURA_ASSERT(false, "Couldn't acquire memory node.");
        return false;
    }
    uAlignmentShift = 0u;
    // unrec +0x00A4: je 0xccdccf
    uAlignmentShift = uAlignmentShift + 16;
    // unrec +0x00B7: je 0xccdce2
    uAlignmentShift = uAlignmentShift + 8;
    // unrec +0x00CA: je 0xccdcf5
    uAlignmentShift = uAlignmentShift + 4;
    // unrec +0x00DD: je 0xccdd08
    uAlignmentShift = uAlignmentShift + 2;
    // unrec +0x00F0: je 0xccdd1b
    uAlignmentShift = uAlignmentShift + 1;
    ASURA_ASSERT(uAlignment == 0 || ((static_cast<size_t>(1) << uAlignmentShift) == uAlignment), "unsupported alignment");
    pxNode->SetAlignmentShift(uAlignmentShift);
    pxNode->m_uPlatformFlags = uPlatformFlags;
    pxNode->SetAllocationType(eEventID);
    pxNode->m_szFilename = szFile;
    pxNode->SetLine(iLine);
    pxNode->SetFrameNum(Asura_Timers::GetFrameNumber());
    pxNode->SetRegisterForCheckpoint(bRegisterForCheckpoint);














    uMinSizeToReport = dbg_uMinAllocSizeToReport;
    if (dbg_bLogAllMemAllocs) {
        uMinSizeToReport = dbg_uMinAllocSizeToReport;
        if (uNumBytes >= uMinSizeToReport) {






            __Asura_LogfileOutput(MEMORYLOGFILE, "Alloc   in frame %4i: [0x%08x] %10i bytes at line %4i of <%s>.\n", Asura_Timers::GetFrameNumber(), pMem, uNumBytes, iLine, szFile);
        }
    }

    if (dbg_bLogExternalAllocs && szExternalFunctionName != NULL) {

        __Asura_OutputToDebugger("+ %s(): %p -> %p, size: %u -> %u, alignment: %u\n", szExternalFunctionName, pMem, pxNode->GetReportedAddress(), uNumBytes, uBytesToAllocate, uAlignment);
    }

    InsertMemoryNode(pxNode);
    return true;
}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::UnregisterAllocation is line 1442, but line 1439 is the first free one
// match: 0x00CCE2C0
// stop: incomplete: partial lift
// Asura_MemoryManagement_Core::UnregisterAllocation
bool Asura_MemoryManagement_Core::UnregisterAllocation(void *pMem, ASURA_MM_EVENT_ID eEventID, const char *szFile, const int iLine, const unsigned int uPlatformFlags, void **ppActualAddress, unsigned int *puActualSize, const char *szExternalFunctionName, const bool bRegisterForCheckpoint)
{
    Asura_MemoryNode *node;
    const char *szFileToOutput;
    Asura_MemoryNode *pxPrevNode;
    unsigned int uMinSizeToReport;
    
    szFileToOutput = szFile;
    node = FindMemoryNode(pMem, &pxPrevNode);
    ASURA_ASSERT(node!=0, "No matching address found for deallocate");
    if (node == NULL) {
        __Asura_LogfileOutput(MEMORYLOGFILE, "No matching address found for deallocate\n");
        __Asura_LogfileOutput(MEMORYLOGFILE, "called from %s, line %d\n", szFileToOutput, iLine);
        return false;
    }
    if (dbg_bLogAllMemDeallocs) {
        uMinSizeToReport = dbg_uMinDeallocSizeToReport;
        if (node->GetReportedSize() >= uMinSizeToReport) {







            __Asura_LogfileOutput(MEMORYLOGFILE, "Dealloc in frame %4i: [0x%08x] %10i bytes at line %4i of <%s>.\n", Asura_Timers::GetFrameNumber(), node->GetReportedAddress(), node->GetReportedSize(), iLine, szFileToOutput);
        }
    }

    if (!g_bIgnoreNewAndDeleteTypeMismatch) {

        if (eEventID == ASURA_DELETE && eEventID != ASURA_DELETE) {


            ASURA_ASSERT(0, "delete called for memory not alloced with new");
            __Asura_LogfileOutput(MEMORYLOGFILE, "delete called for memory not alloced with new\n");
            __Asura_LogfileOutput(MEMORYLOGFILE, "no information on location of delete\n");
        } else {
            if (eEventID == ASURA_DELETEARRAY && node->m_uAllocationType != 2u) {


                ASURA_ASSERT(0, "delete [] called for memory not alloced with new []");
                __Asura_LogfileOutput(MEMORYLOGFILE, "delete [] called for memory not alloced with new []\n");
                __Asura_LogfileOutput(MEMORYLOGFILE, "no information on location of delete\n");
            } else {
                if (eEventID == ASURA_DELETEALIGN && node->m_uAllocationType != 1u) {


                    ASURA_ASSERT(0, "delete align called for memory not alloced with new align");
                    __Asura_LogfileOutput(MEMORYLOGFILE, "delete align called for memory not alloced with new align\n");
                    __Asura_LogfileOutput(MEMORYLOGFILE, "called from %s, line %d\n", szFileToOutput, iLine);
                } else {
                    if (eEventID == ASURA_DEALLOC && node->m_uAllocationType != 3u) {

                        ASURA_ASSERT(0, "Deallocate called for memory not alloced by Allocate");
                        __Asura_LogfileOutput(MEMORYLOGFILE, "Deallocate called for memory not alloced my Allocate\n");
                        __Asura_LogfileOutput(MEMORYLOGFILE, "called from %s, line %d\n", szFileToOutput, iLine);
                    }
                }
            }
        }
    }





    if (ppActualAddress != NULL) {

        *ppActualAddress = node->m_pActualAddress;
    }

    if (puActualSize != NULL) {

        *puActualSize = node->m_uActualSize;
    }

    if (dbg_bLogExternalAllocs && szExternalFunctionName != NULL) {

        __Asura_OutputToDebugger("- %s(): %p -> %p\n", szExternalFunctionName, pMem, node->GetReportedAddress());
    }

    ReleaseMemoryNode(node, pxPrevNode, bRegisterForCheckpoint);
    return true;
}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::Allocate is line 1532, but line 1529 is the first free one
// match: 0x00CCE880
// stop: incomplete: partial lift
// Asura_MemoryManagement_Core::Allocate
void *Asura_MemoryManagement_Core::Allocate(unsigned int uNumBytes, ASURA_MM_EVENT_ID eEventID, unsigned int uAlignment, const char *szFile, int iLine, unsigned int uPlatformFlags, unsigned int uReturnAddr)
{
    // pdbx: partial lift (5 of 351 instructions unrecognised)
    bool bRegisterForCheckpoint;
    unsigned int uBytesToAllocate;
    void *pActualAddress;
    void *pMem;
    unsigned int uActualSize;
    bool bDumpSummary;
    unsigned int uOffset;
    bRegisterForCheckpoint = true;
    if (szFile == NULL) {
        szFile = szUNKNOWN_FILE;
        bRegisterForCheckpoint = false;
    }










    if (uNumBytes == 0u) {
        uNumBytes = 1u;
    }
    ClearMemoryLogfileIfNecessary();
    if (g_bInsideAllocate) {

        ASURA_ASSERT(false, "recursive call to allocate");
    }

    g_bInsideAllocate = true;

    if (eEventID <= ASURA_REGISTER_EXTERNAL_ALLOC) {
        // unrec +0x00C6: jmp dword ptr [ecx*4 + 0xccedb4]


        m_uEventCount_New = m_uEventCount_New + 1;
        ASURA_ASSERT(!uAlignment, "cannot be aligned");
        // unrec +0x012C: jmp 0xcceb02



        m_uEventCount_NewArray = m_uEventCount_NewArray + 1;
        ASURA_ASSERT(!uAlignment, "cannot be aligned");
        // unrec +0x0190: jmp 0xcceb02



        m_uEventCount_NewAlign = m_uEventCount_NewAlign + 1;
        // unrec +0x01AA: jmp 0xcceb02



        m_uEventCount_Alloc = m_uEventCount_Alloc + 1;
        ASURA_ASSERT(!uAlignment, "cannot be aligned");
        // unrec +0x020E: jmp 0xcceb02



        m_uEventCount_RegisterExternalAlloc = m_uEventCount_RegisterExternalAlloc + 1;
    } else {



        ASURA_ASSERT(0, "Unexpected case");
        g_bInsideAllocate = false;
        return NULL;
    }





    uBytesToAllocate = uNumBytes + uAlignment;





    if (g_uMaxMemToAllocate != 0u && m_uTotalMemoryCurrentlyAlloced + uBytesToAllocate > g_uMaxMemToAllocate) {

        ASURA_ASSERT(false, "Out of memory (based on limit set by SetMaxMemToAllocate)");
        g_bInsideAllocate = false;
        return NULL;

    } else {

        pMem = ASURA_MM_GET_MEM(uBytesToAllocate);
    }

    if (pMem == NULL) {

        ASURA_ASSERT(false, "Out of memory!");
        __Asura_OutputToDebugger("out of memory (tried to alloc %u bytes, %u bytes allocated\n", uBytesToAllocate, m_uTotalMemoryCurrentlyAlloced);




        if (dbg_bDumpMallocInfoWhenOutOfMemory) {

            bDumpSummary = true;
            if (bDumpSummary) {

                DumpMallocSummary(NULL, NULL);

            } else {

                DumpMallocInfo(NULL, NULL, 1181u);
            }
        }

        g_bInsideAllocate = false;
        return NULL;
    }


    pActualAddress = pMem;


    uActualSize = uBytesToAllocate;

    if (!RegisterAllocation(pMem, uNumBytes, uBytesToAllocate, eEventID, uAlignment, szFile, iLine, uPlatformFlags, uReturnAddr, NULL, bRegisterForCheckpoint)) {

        _aligned_free(pMem);
        g_bInsideAllocate = false;
        return NULL;
    }






    if (uAlignment != 0u) {

        uOffset = (uAlignment - reinterpret_cast<unsigned int>(pMem)) & (uAlignment - 1); // RULE-EXCEPTION: R4, pointer alignment arithmetic
        pMem = static_cast<unsigned char *>(pMem) + uOffset;
    }
















    Asura_MemoryManagement_System::Platform_FillMem(pActualAddress, uActualSize, eEventID, uAlignment, pMem, uNumBytes);


    m_uTotalMemoryAllocedOverall = m_uTotalMemoryAllocedOverall + uActualSize;
    m_uTotalMemoryCurrentlyAlloced = m_uTotalMemoryCurrentlyAlloced + uActualSize;

    if (m_uTotalMemoryCurrentlyAlloced > m_uPeakMemoryUsage) {

        m_uPeakMemoryUsage = m_uTotalMemoryCurrentlyAlloced;
    }

    m_uTotalMemoryAllocations = m_uTotalMemoryAllocations + 1;
    m_uCurrentMemoryAllocations = m_uCurrentMemoryAllocations + 1;
    if (m_uCurrentMemoryAllocations > m_uPeakMemoryAllocations) {

        m_uPeakMemoryAllocations = m_uCurrentMemoryAllocations;
    }

    g_bInsideAllocate = false;
    return pMem;
}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::Deallocate is line 1714, but line 1711 is the first free one
// match: 0x00CCEFA0
// stop: incomplete: partial lift
// Asura_MemoryManagement_Core::Deallocate
void Asura_MemoryManagement_Core::Deallocate(void *pMem, ASURA_MM_EVENT_ID eEventID, const char *szFile, int iLine)
{
    // pdbx: partial lift (5 of 119 instructions unrecognised)
    void *pActualAddress;
    unsigned int uActualSize;
    if (pMem == NULL) {
        return;
    }
    ClearMemoryLogfileIfNecessary();
    if (eEventID - 5 <= ASURA_REGISTER_EXTERNAL_ALLOC) {
        // unrec +0x005E: jmp dword ptr [edx*4 + 0xccf1d4]

        m_uEventCount_Delete = m_uEventCount_Delete + 1;
        // unrec +0x007A: jmp 0xccf0cb



        m_uEventCount_DeleteArray = m_uEventCount_DeleteArray + 1;
        // unrec +0x0094: jmp 0xccf0cb



        m_uEventCount_DeleteAlign = m_uEventCount_DeleteAlign + 1;
        // unrec +0x00AE: jmp 0xccf0cb



        m_uEventCount_Dealloc = m_uEventCount_Dealloc + 1;
        // unrec +0x00C5: jmp 0xccf0cb



        m_uEventCount_UnregisterExternalAlloc = m_uEventCount_UnregisterExternalAlloc + 1;
    } else {



        ASURA_ASSERT(0, "Unexpected case");
    }






    if (!UnregisterAllocation(pMem, eEventID, szFile, iLine, 0u, &pActualAddress, &uActualSize, NULL, true)) {

        return;
    }

    m_uTotalMemoryCurrentlyAlloced = m_uTotalMemoryCurrentlyAlloced - uActualSize;
    m_uCurrentMemoryAllocations = m_uCurrentMemoryAllocations - 1;
    m_uTotalMemoryDeallocations = m_uTotalMemoryDeallocations + 1;











    Asura_MemoryManagement_System::Platform_FillMem(pActualAddress, uActualSize, eEventID, 0u, NULL, 0u);


    _aligned_free(pActualAddress);

    Asura_MemoryManagement_System::Platform_PostDeallocate();
}
// match: 0x00CCF280
// Asura_MemoryManagement_Core::GetAllocInfo
bool Asura_MemoryManagement_Core::GetAllocInfo(void *pMem, ASURA_MM_EVENT_ID *peEventID, unsigned int *puSize, unsigned int *puAlignment)
{
    Asura_MemoryNode *pxPrevNode;
    const Asura_MemoryNode *pxNode;
    pxNode = FindMemoryNode(pMem, &pxPrevNode);
    if (pxNode == NULL) {
        return false;
    }
    if (peEventID != NULL) {
        *peEventID = static_cast<ASURA_MM_EVENT_ID>(pxNode->m_uAllocationType);
    }
    if (puSize != NULL) {
        *puSize = pxNode->GetReportedSize();
    }
    if (puAlignment != NULL) {
        *puAlignment = 1 << pxNode->m_uAlignShift;
    }
    return true;
} // pdbx: the closing brace's line entry is line 1800
// pdbx: overlap: the first line entry of PrepareMallocDumpLine is line 1808, but line 1806 is the first free one
// match: 0x00CD0130
static unsigned int PrepareMallocDumpLine(const char *szFmt, ...)
{
    va_list xArgs;
    unsigned int uLen;
    va_start(xArgs, szFmt);
    uLen = Asura_PrintfToBfr(g_szMallocDumpLineBfr, szFmt, xArgs, 1024u, true);
    va_end(xArgs);
    return uLen;
} // pdbx: the closing brace's line entry is line 1814
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::Checkpoint is line 1819, but line 1819 is the first free one
// match: 0x00CCF390
// stop: incomplete: partial lift
// Asura_MemoryManagement_Core::Checkpoint
bool Asura_MemoryManagement_Core::Checkpoint(int iState)
{
    // pdbx: partial lift (3 of 176 instructions unrecognised)
    bool bIsClean;
    static int ls_aiCounter[5];
    Asura_MemoryManagement_Core_State &xState = m_axPreviousStates[iState];
    char szLogfileName[38];
    static unsigned char ucIgnore;
    bool bSetupOK;
    bIsClean = true;
    if (!g_bCommandConsoleDataInitialised) {
        g_bCommandConsoleDataInitialised = true;
        Asura_CommandConsole::AddCmd(L"Profile.DumpMallocInfo", Asura_MemoryManagement_Core::ConsoleCmd_DumpMallocInfo);
        Asura_CommandConsole::AddCmd(L"Profile.DumpMallocSummary", Asura_MemoryManagement_Core::ConsoleCmd_DumpMallocSummary);
    }
    ASURA_ASSERT(0 <= iState && iState < ASURA_MM_STATE_NUM_TYPES, "State out of range");
    if (iState >= 0) {
        if (iState >= 5) {
            return bIsClean;
        }
        // unrec +0x00D1: lea edx, [ecx + eax*8 + 0x20058]
        // unrec +0x00D8: mov dword ptr [ebp - 0x54], edx
        if (xState.m_uNumberOfCheckpointAllocations != -1) {
            if (xState.m_uNumberOfCheckpointAllocations == m_uNumberOfCheckpointMemoryNodes) {
                if (xState.m_uSizeOfCheckpointAllocations != m_uTotalMemoryInCheckpointMemoryNodes) {
                    Asura_PrintfToBfr(szLogfileName, "Memory_Checkpoint_Leak_State_%02i-%1i.txt", 38u, true, iState, ls_aiCounter[iState] ^ 1);
                    if (Asura_MemoryManagement_System::ShouldDumpFullInfoAtCheckpoint()) {
                        DumpMallocInfo(szLogfileName, NULL, 1501u);
                    } else {
                        DumpMallocSummary(szLogfileName, NULL);
                    }












                    AsuraAssert_CheckForInitialise();
                    if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
                        bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\core\\asura_memorymanagement.cpp", 1819 + 47, "0", &ucIgnore);
                        if (bSetupOK) {
                            (void)Asura_AssertfFired("Memory environment has changed since the last time in this state. Previous: %i allocs, %u bytes. Current: %i allocs, %u bytes. See comment for explanation (compare files ending in %02i-%1i).", xState.m_uNumberOfCheckpointAllocations, xState.m_uSizeOfCheckpointAllocations, m_uNumberOfCheckpointMemoryNodes, m_uTotalMemoryInCheckpointMemoryNodes, iState, ls_aiCounter[iState] ^ 1);
                        }
                    }
                    bIsClean = false;
                }
                xState.m_uNumberOfCheckpointAllocations = m_uNumberOfCheckpointMemoryNodes;
                xState.m_uSizeOfCheckpointAllocations = m_uTotalMemoryInCheckpointMemoryNodes;
                ls_aiCounter[iState] = ls_aiCounter[iState] ^ 1;
                Asura_PrintfToBfr(szLogfileName, "Memory_Checkpoint_Last_State_%02i-%1i.txt", 38u, true, iState, ls_aiCounter[iState] ^ 1);
                if (Asura_MemoryManagement_System::ShouldDumpFullInfoAtCheckpoint()) {
                    DumpMallocInfo(szLogfileName, NULL, 1501u);

                } else {

                    DumpMallocSummary(szLogfileName, NULL);
                }

            }
        }
    }
    return bIsClean;
} // pdbx: the closing brace's line entry is line 1890
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::DumpMallocInfo is line 1893, but line 1893 is the first free one
// match: 0x00CCF760
// stop: incomplete: partial lift
// Asura_MemoryManagement_Core::DumpMallocInfo
void Asura_MemoryManagement_Core::DumpMallocInfo(const char *szFilenameNoPath, const char *szPath, unsigned int uFlags)
{
    bool bWasEnabled;
    char szLineBfr[1024];
    char szFileName[256];
    bWasEnabled = bEnableMemoryManager;
    bEnableMemoryManager = false;
    
    
    Asura_PrintfToBfr(szFileName, "%s%s", 256u, true, MALLOC_DUMP_DEFAULT_PATH, MALLOC_INFO_DUMP_DEFAULT_FILE);


    __Asura_OutputToDebugger("Dumping malloc info to \"%s\".\n", szFileName);

    Asura_MemoryManagement_System::BeginMallocDump(szFileName);


    g_szMallocDumpLineBfr = szLineBfr;



    DumpAllocationsInfo(true, uFlags);
    DumpAllocationsInfo(false, uFlags);

    g_szMallocDumpLineBfr = NULL;

    Asura_MemoryManagement_System::EndMallocDump();






    __Asura_OutputToDebugger("Finished dumping malloc info to \"%s\".\n", szFileName);

    bEnableMemoryManager = bWasEnabled;

}



































// match: 0x00CCF950
// stop: incomplete: partial lift
// Asura_MemoryManagement_Core::DumpAllocationsInfo
void Asura_MemoryManagement_Core::DumpAllocationsInfo(const bool bRegisterForCheckpoint, const unsigned int uFlags)
{
    // pdbx: partial lift (23 of 414 instructions unrecognised)
    int iNumOutputToDebugger;
    unsigned int uLen;
    int i;
    const Asura_MemoryNode *pxNode;








    if (bRegisterForCheckpoint) {



        uLen = PrepareMallocDumpLine("Memory dump (tracked by checkpoint): %u bytes outstanding in %i allocations.\n", m_uTotalMemoryInCheckpointMemoryNodes, m_uNumberOfCheckpointMemoryNodes);
        Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
    } else {



        uLen = PrepareMallocDumpLine("\n\nMemory dump (NOT tracked by checkpoint): %u bytes outstanding in %i allocations.\n", m_uTotalMemoryInActiveMemoryNodes - m_uTotalMemoryInCheckpointMemoryNodes, m_uNumberOfActiveMemoryNodes - m_uNumberOfCheckpointMemoryNodes);
        Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
    }
    // unrec +0x00B3: je 0xccfa2e


    uLen = PrepareMallocDumpLine("Current frame number: %u\n", Asura_Timers::GetFrameNumber());
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);

    uLen = PrepareMallocDumpLine("\n");
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
    // unrec +0x0107: je 0xccfa7c
    uLen = PrepareMallocDumpLine("File and line\t");
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
    // unrec +0x0134: je 0xccfaa9
    uLen = PrepareMallocDumpLine("Platform flags\t");
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
    // unrec +0x015F: je 0xccfad4
    uLen = PrepareMallocDumpLine("Bytes\t");
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
    // unrec +0x018C: je 0xccfb01
    uLen = PrepareMallocDumpLine("Reported size\t");
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
    // unrec +0x01B7: je 0xccfb2c
    uLen = PrepareMallocDumpLine("Return addr\t");
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
    // unrec +0x01E2: je 0xccfb57
    uLen = PrepareMallocDumpLine("Extra info\t");
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
    // unrec +0x020D: je 0xccfb88
    uLen = PrepareMallocDumpLine("Actual address\t");
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
    // unrec +0x0240: je 0xccfbbb
    uLen = PrepareMallocDumpLine("Reported addr\t");
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
    // unrec +0x0271: je 0xccfbec
    uLen = PrepareMallocDumpLine("Frame\t");
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
    uLen = PrepareMallocDumpLine("\n\n");
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
    iNumOutputToDebugger = 0;
    i = 0;
    for (; i < 32768; i = i + 1) {
        pxNode = m_apxHashTable[i];
        for (; pxNode != NULL; pxNode = pxNode->m_pxNextNode) {
            // unrec +0x0332: je 0xccfd1a
            iNumOutputToDebugger = iNumOutputToDebugger + 1;
            if (iNumOutputToDebugger < 16) {
                __Asura_OutputToDebugger("%s(%u)\n\t(%i bytes)\tframe %i\t%s\n", pxNode->m_szFilename, pxNode->m_uLine, pxNode->GetReportedSize(), pxNode->m_uFrameNum, GetExtraNodeInfo(pxNode));
            }
            // unrec +0x03D9: jne 0xccfd33
            if (!bRegisterForCheckpoint) {
                // unrec +0x03F2: je 0xccfd51
                if (!bRegisterForCheckpoint) {
                    continue;
                }
                // unrec +0x0407: je 0xccfd9f
                uLen = PrepareMallocDumpLine("%s @ %u\t", pxNode->m_szFilename, pxNode->m_uLine);
                Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
                // unrec +0x0457: je 0xccfddc
                uLen = PrepareMallocDumpLine("0x%08X\t", pxNode->m_uPlatformFlags);
                Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
                // unrec +0x0492: je 0xccfe17
                uLen = PrepareMallocDumpLine("%u\t", pxNode->m_uActualSize);
                Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
                // unrec +0x04CF: je 0xccfe56
                uLen = PrepareMallocDumpLine("%u\t", pxNode->GetReportedSize());
                Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
                // unrec +0x050C: je 0xccfe97
                uLen = PrepareMallocDumpLine("%s\t", GetExtraNodeInfo(pxNode));
                Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
                // unrec +0x054D: je 0xccfed1
                uLen = PrepareMallocDumpLine("0x%08X\t", pxNode->m_pActualAddress);
                Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
                // unrec +0x0589: je 0xccff10
                uLen = PrepareMallocDumpLine("0x%08X\t", pxNode->GetReportedAddress());
                Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
                // unrec +0x05C6: je 0xccff54
                uLen = PrepareMallocDumpLine("%u\t", pxNode->m_uFrameNum);
                Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);
                uLen = PrepareMallocDumpLine("\n");
                Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, uLen);





















                // unrec +0x062D: jmp 0xccfc5e
                // unrec +0x0632: jmp 0xccfc2b



            }
        }
    }
} // pdbx: the closing brace's line entry is line 2110









// match: 0x00CD0B80
static void DumpMallocSummaryOutputData(unsigned int uHash, const DumpMallocSummaryNode *pxNode)
{
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, PrepareMallocDumpLine("%s\t", pxNode->m_szFilename));
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, PrepareMallocDumpLine("%i\t", pxNode->m_uLine));
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, PrepareMallocDumpLine("0x%08X\t", pxNode->m_uPlatformFlags));
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, PrepareMallocDumpLine("%i\t", pxNode->m_uTotalActualSize));
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, PrepareMallocDumpLine("%i\t", pxNode->m_uTotalReportedSize));
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, PrepareMallocDumpLine("%i\t", pxNode->m_uNumAllocations));
    Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, PrepareMallocDumpLine("\n"));
}




// match: 0x00CD01B0
unsigned int Asura_GetHashID_Simple(const char *szString)
{
    unsigned int uHash;
    char cThisChar;
    if (szString == NULL) {
        return 0u;
    }
    uHash = 0u;
    for (; *szString; szString = szString + 1) {
        cThisChar = *szString;
        if (cThisChar >= 'A' && cThisChar <= 'Z') {

            cThisChar = static_cast<char>(cThisChar + 32);
        } else {
            if (cThisChar == '\\') {


                cThisChar = '/';
            }
        }
        uHash = (uHash << 5) - uHash + cThisChar;
    }

    return uHash;
}

// match: 0x00CD0270
// stop: incomplete: partial lift
// Asura_MemoryManagement_Core::DumpMallocSummary
void Asura_MemoryManagement_Core::DumpMallocSummary(const char *szFilenameNoPath, const char *szPath)
{
    bool bWasEnabled;
    char szLineBfr[1024];
    char szFileName[256];
    bWasEnabled = bEnableMemoryManager;
    bEnableMemoryManager = false;


    
    
    Asura_PrintfToBfr(szFileName, "%s%s", 256u, true, MALLOC_DUMP_DEFAULT_PATH, MALLOC_SUMMARY_DUMP_DEFAULT_FILE);
    __Asura_OutputToDebugger("Dumping malloc summary to \"%s\".\n", szFileName);
    Asura_MemoryManagement_System::BeginMallocDump(szFileName);
    g_szMallocDumpLineBfr = szLineBfr;


    DumpAllocationsSummary(true);
    DumpAllocationsSummary(false);

    g_szMallocDumpLineBfr = NULL;

    Asura_MemoryManagement_System::EndMallocDump();

    __Asura_OutputToDebugger("Finished dumping malloc summary to \"%s\".\n", szFileName);

    bEnableMemoryManager = bWasEnabled;


}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::DumpAllocationsSummary is line 2202, but line 2199 is the first free one
// match: 0x00CD0450
// stop: incomplete: partial lift
// Asura_MemoryManagement_Core::DumpAllocationsSummary
void Asura_MemoryManagement_Core::DumpAllocationsSummary(const bool bRegisterForCheckpoint)
{
    // pdbx: partial lift (5 of 353 instructions unrecognised)
    int i;
    const Asura_MemoryNode *pxNode;
    unsigned int uHash;
    unsigned int uReportedSize;
    DumpMallocSummaryNode *pxSummaryNode;
    const char *szFilename;
    unsigned int uPlatformFlags;
    unsigned int uLine;
    unsigned int uActualSize;
    bool bInserted;
    static unsigned char ucIgnore;
    bool bSetupOK;
    if (bRegisterForCheckpoint) {
        Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, PrepareMallocDumpLine("Memory dump (tracked by checkpoint): %u bytes outstanding in %i allocations.\n\n", m_uTotalMemoryInCheckpointMemoryNodes, m_uNumberOfCheckpointMemoryNodes));
        Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, PrepareMallocDumpLine("File\tLine\tPlatform-flags\tActual Bytes\tReported Bytes\tNum Allocations\n\n"));
    } else {
        Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, PrepareMallocDumpLine("\n\nMemory dump (NOT tracked by checkpoint): %u bytes outstanding in %i allocations.\n\n", m_uTotalMemoryInActiveMemoryNodes - m_uTotalMemoryInCheckpointMemoryNodes, m_uNumberOfActiveMemoryNodes - m_uNumberOfCheckpointMemoryNodes));
        Asura_MemoryManagement_System::AddMallocDumpLine(g_szMallocDumpLineBfr, PrepareMallocDumpLine("File\tLine\tPlatform-flags\tActual Bytes\tReported Bytes\tNum Allocations\n\n"));
    }
    Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> > xSummaryHashTable(32u, NULL);
    i = 0;
    for (; i < 32768; i = i + 1) {
        pxNode = m_apxHashTable[i];
        for (; pxNode != NULL; pxNode = pxNode->m_pxNextNode) {
            // unrec +0x0130: jne 0xcd058a
            if (!bRegisterForCheckpoint) {
                // unrec +0x0146: je 0xcd05a2
                if (!bRegisterForCheckpoint) {
                    continue;
                }
                szFilename = pxNode->m_szFilename;
                uLine = pxNode->m_uLine;
                uPlatformFlags = pxNode->m_uPlatformFlags;
                uActualSize = pxNode->m_uActualSize;
                uReportedSize = pxNode->GetReportedSize();

                
                uHash = Asura_GetHashID_Simple(szFilename) + uLine + uPlatformFlags;
                Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> > xIt = xSummaryHashTable.FindIterator(uHash);
                if (xIt.IsValid()) {
                    xIt.GetData();
                }
                pxSummaryNode = NULL;
                if (pxSummaryNode == NULL) {
                    pxSummaryNode = static_cast<DumpMallocSummaryNode *>(operator new(24u));
                    if (pxSummaryNode == NULL) {
                        ASURA_ASSERT(false, "Failed to allocate node when creating summary hash-tree.");
                    } else {
                        pxSummaryNode->m_szFilename = szFilename;
                        pxSummaryNode->m_uLine = uLine;
                        pxSummaryNode->m_uPlatformFlags = uPlatformFlags;
                        pxSummaryNode->m_uNumAllocations = 1u;
                        pxSummaryNode->m_uTotalActualSize = uActualSize;
                        pxSummaryNode->m_uTotalReportedSize = uReportedSize;
                        bInserted = xSummaryHashTable.Insert(uHash, pxSummaryNode);
                        if (!bInserted) {
                            ASURA_ASSERT(false, "Failed to add node when creating summary hash-tree.");
                            operator delete(pxSummaryNode);
                        }
                    }
                } else {




                    AsuraAssert_CheckForInitialise();
                    if (ucIgnore != g_ucAssertIgnoreCounter) {
                        if (uLine == pxSummaryNode->m_uLine) {
                            if (Asura_GetHashID_Simple(szFilename) == Asura_GetHashID_Simple(pxSummaryNode->m_szFilename)) {
                                if (uPlatformFlags != pxSummaryNode->m_uPlatformFlags) {
                                    bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\core\\asura_memorymanagement.cpp", 2202 + 75, "uLine == pxSummaryNode->m_uLine && Asura_GetHashID_Simple(szFilename) == Asura_GetHashID_Simple(pxSummaryNode->m_szFilename) && uPlatformFlags == pxSummaryNode->m_uPlatformFlags", &ucIgnore);
                                    if (bSetupOK) {
                                        (void)Asura_AssertfFired("Unexpected file and line, these should be the same - possible hash collision in DumpMallocSummary\nHashTable Node line %d, file %s, platform-flags 0x%08X\nSummary Node line %d, file %s, platform-flags 0x%08X\n", uLine, szFilename, uPlatformFlags, pxSummaryNode->m_uLine, pxSummaryNode->m_szFilename, pxSummaryNode->m_uPlatformFlags);
                                    }
                                }
                                pxSummaryNode->m_uTotalActualSize = pxSummaryNode->m_uTotalActualSize + uActualSize;
                                pxSummaryNode->m_uTotalReportedSize = pxSummaryNode->m_uTotalReportedSize + uReportedSize;
                                pxSummaryNode->m_uNumAllocations = pxSummaryNode->m_uNumAllocations + 1;
                                // unrec +0x04C2: jmp 0xcd0561
                                // unrec +0x04C7: jmp 0xcd053d
                                Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> > xIt = xSummaryHashTable.BeginIteration();
                                while (xIt.IsIterating()) {
                                    xIt.GetData();
                                    DumpMallocSummaryNode *pxSummary = xIt.GetData();
                                    DumpMallocSummaryOutputData(xIt.GetKey(), pxSummary);
                                    operator delete(pxSummary);
                                    xIt.Next();
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2295
// pdbx: overlap: the first line entry of Asura_MemoryManagement_Core::GetExtraNodeInfo is line 2311, but line 2309 is the first free one
// match: 0x00CD0CF0
// Asura_MemoryManagement_Core::GetExtraNodeInfo
const char *Asura_MemoryManagement_Core::GetExtraNodeInfo(const Asura_MemoryNode *pxNode)
{
    const char *szExtraInfo = "";
    if (pxNode->m_szFilename != NULL) {
        if (strstr(pxNode->m_szFilename, "Asura_String.h") || strstr(pxNode->m_szFilename, "asura_string.h")) {
            szExtraInfo = static_cast<const char *>(pxNode->GetReportedAddress());
        } else if (strstr(pxNode->m_szFilename, "Asura_String.cpp") || strstr(pxNode->m_szFilename, "asura_string.cpp")) {
            if (pxNode->GetReportedSize() > 4u) {
                const char *pcBuffer = static_cast<const char *>(pxNode->GetReportedAddress());
                const char *szFormatString;
                if (*pcBuffer && pcBuffer[1]) {
                    szFormatString = "%s";
                } else {
                    szFormatString = "%S";
                }
                static char szBuffer[128];
                const unsigned int uBufferSize = 128u;
                Asura_PrintfToBfr(szBuffer, szFormatString, uBufferSize, true, pxNode->GetReportedAddress());
                szExtraInfo = szBuffer;
            }
        } else if (pxNode->m_uLine != 64u && (strstr(pxNode->m_szFilename, "Asura_NameTree.h") || strstr(pxNode->m_szFilename, "asura_nametree.h"))) {
            szExtraInfo = static_cast<const Asura_String *>(pxNode->GetReportedAddress())->GetString();
        }
    }
    return szExtraInfo;
} // pdbx: the closing brace's line entry is line 2353










// match: 0x00CD0F20
// Asura_MemoryManagement_System::GetDefaultMallocDumpPath
const char *Asura_MemoryManagement_System::GetDefaultMallocDumpPath()
{
    return MALLOC_DUMP_DEFAULT_PATH;
}
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::GetMemoryLeakFilename is line 2379, but line 2376 is the first free one
// match: 0x00CD0F60
// Asura_MemoryManagement_System::GetMemoryLeakFilename
const char *Asura_MemoryManagement_System::GetMemoryLeakFilename()
{
    return szMEMORY_LEAK_FILE;
} // pdbx: the closing brace's line entry is line 2381
// pdbx: overlap: the first line entry of Asura_MemoryManagement_System::IsInsideAlloc is line 2384, but line 2383 is the first free one
// match: 0x00CD0FA0
// Asura_MemoryManagement_System::IsInsideAlloc
bool Asura_MemoryManagement_System::IsInsideAlloc()
{
    return g_bInsideAllocate;
} // pdbx: the closing brace's line entry is line 2386




































// match: 0x00CD0FE0
// Asura_MemoryUtility::Initialise
void Asura_MemoryUtility::Initialise()
{
    Asura_MemoryUtility::Platform_Initialise();
}
// pdbx: overlap: the first line entry of Asura_MemoryUtility::Shutdown is line 2435, but line 2432 is the first free one
// match: 0x00CD1030
// Asura_MemoryUtility::Shutdown
void Asura_MemoryUtility::Shutdown()
{
    Asura_MemoryUtility::Platform_Shutdown();
} // pdbx: the closing brace's line entry is line 2437

// match: 0x00CD1080
// Asura_MemoryUtility::Allocate
void *Asura_MemoryUtility::Allocate(unsigned int uNumBytes)
{
    void *pMem;
    pMem = Asura_MemoryUtility::Platform_PreAllocate(uNumBytes);
    if (pMem != NULL) {
        return pMem;
    }

    pMem = malloc(uNumBytes);
    return Asura_MemoryUtility::Platform_PostAllocate(pMem);
}



// match: 0x00CD1110
// Asura_MemoryUtility::Deallocate
void Asura_MemoryUtility::Deallocate(void *pMem)
{
    if (Asura_MemoryUtility::Platform_PreDeallocate(pMem)) {

        return;
    }

    free(pMem);

    Asura_MemoryUtility::Platform_PostDeallocate(pMem);
}




// match: 0x00CD11A0
extern "C" void *Asura_C_UtilityAllocate(unsigned int uNumBytes)
{
    return Asura_MemoryUtility::Allocate(uNumBytes);
}
// match: 0x00CD11F0
extern "C" void Asura_C_UtilityDeallocate(void *pMem)
{
    Asura_MemoryUtility::Deallocate(pMem);
}

// pdbx: globals the PDB places in Asura_MemoryManagement.obj (their lines are not recorded):
//   0x01936E54  const unsigned char Asura_MemoryManagement_System::ucFillValueAllocate;
//   0x01936E55  const unsigned char Asura_MemoryManagement_System::ucFillValueFree;
//   0x01936E58  const unsigned int Asura_MemoryManagement_System::uiFillValueAllocate;
//   0x01936E5C  const unsigned int Asura_MemoryManagement_System::uiFillValueFree;
//   0x01A2CD5C  const char *MEMORYLOGFILE;
//   0x01A2CD60  const char *szMEMORY_LEAK_FILE;
//   0x01A2CD64  const char *MALLOC_DUMP_DEFAULT_PATH;
//   0x01A2CD68  const char *MALLOC_INFO_DUMP_DEFAULT_FILE;
//   0x01A2CD6C  const char *MALLOC_SUMMARY_DUMP_DEFAULT_FILE;
//   0x01A2CD70  const char *szUNKNOWN_FILE;
//   0x01A2CD74  bool Asura_MemoryManagement_System::s_bMultithreadingEnabled;
//   0x01A2CD75  bool g_bReportMemoryLeaksOnShutdown;
//   0x01A48A50  char g_szMallocDumpOutputBfr[1048576];
//   0x01B48A51  bool dbg_bLogExternalAllocs;
//   0x01B48A52  bool dbg_bLogAllMemAllocs;
//   0x01B48A53  bool dbg_bLogAllMemDeallocs;
//   0x01B48A54  Asura_MemoryManagement_Core *g_pxMMCore;
//   0x01B48A58  unsigned int dbg_uMinAllocSizeToReport;
//   0x01B48A5C  unsigned int dbg_uMinDeallocSizeToReport;
//   0x01B48A60  bool g_bClearedMemoryLogfile;
//   0x01B48A61  bool g_bCommandConsoleDataInitialised;
//   0x01B48A62  bool Asura_MemoryManagement_System::s_bMemoryLeak;
//   0x01B48A63  bool Asura_MemoryManagement_System::s_bDumpFullInfoAtCheckpoint;
//   0x01B48A64  void (__cdecl *Asura_MemoryManagement_System::s_pfnCheckpointCallback)(int);
//   0x01B48A68  bool g_bIgnoreNewAndDeleteTypeMismatch;
//   0x01B48A69  bool g_bMallocDumpFileNeedsClearing;
//   0x01B48A6C  unsigned int g_uMaxMemToAllocate;
//   0x01B48A70  const char *g_szMallocDumpFilename;
//   0x01B48A74  unsigned int g_uMallocDumpOutputBfrLenUsed;
//   0x01B48A7A  bool dbg_bDumpMallocInfoWhenOutOfMemory;
//   0x01B48A7B  bool g_bInsideAllocate;
//   0x01B48A8C  char *g_szMallocDumpLineBfr;
//   0x01B48A91  bool dbg_bIncludeDifferentSizesInMallocSummary;

// pdbx: functions the PDB places in Asura_MemoryManagement.obj whose lines are in other files (or that have none):
//   0x00CD20F0  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:137
//   0x00CD1240  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:152
//   0x00CD1440  Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *>::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:315
//   0x00CD14A0  Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *>::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:322
//   0x00CD19C0  Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *>::GetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:327
//   0x00CD21A0  Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *>::SetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:329
//   0x00CD15F0  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:370
//   0x00CD1680  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::~Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:386
//   0x00CD1A50  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::SetNumBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:433
//   0x00CD1890  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:453
//   0x00CD16E0  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:520
//   0x00CD21F0  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:591
//   0x00CD1C50  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:607
//   0x00CD1750  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::FindIterator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:635
//   0x00CD22C0  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::AllocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:687
//   0x00CD2750  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::DeallocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:717
//   0x00CD2450  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::AllocateBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:738
//   0x00CD2550  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::DeallocateBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:759
//   0x00CD1CB0  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::Hash  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:782
//   0x00CD1D30  Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >::InsertReturningBucket  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:789
//   0x00CD27F0  Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *>::Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:863
//   0x00CD2860  Asura_CollectionHelper_Allocation::Allocate<Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:48
//   0x00CD2B70  Asura_CollectionHelper_Allocation::Deallocate<Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:49
//   0x00CD28D0  Asura_CollectionHelper_Allocation::AllocateArray<Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x00CD2940  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x00CD2020  Asura_CollectionIterator_Factory<Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> > >::CreateInvalid<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:68
//   0x00CD2080  Asura_CollectionIterator_Factory<Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> > >::Create<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x00CD1FA0  Asura_CollectionIterator_Factory<Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> > >::Create<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00CD1A00  Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:41
//   0x00CD2AF0  Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >::GetBucket  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:45
//   0x00CD2B30  Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >::GetNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:46
//   0x00CD1340  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:101
//   0x00CD13A0  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:108
//   0x00CD13F0  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >::IsValid  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:110
//   0x00CD12A0  Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:164
//   0x00CD2140  Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >::Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:173
//   0x00CD2600  Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >::Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> ><Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:174
//   0x00CD2660  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >::Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:198
//   0x00CD29C0  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >::Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> ><Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:214
//   0x00CD18F0  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,DumpMallocSummaryNode *,Asura_Default_Hash<unsigned int> >,DumpMallocSummaryNode *,Asura_CollectionNode_HashTable<unsigned int,DumpMallocSummaryNode *> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:303
//   0x00CD2A90  Asura_Pair<unsigned int,DumpMallocSummaryNode *>::Asura_Pair<unsigned int,DumpMallocSummaryNode *>  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:50
//   0x00CD1500  Asura_Pair<unsigned int,DumpMallocSummaryNode *>::GetValue1  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x00CD1540  Asura_Pair<unsigned int,DumpMallocSummaryNode *>::GetPointer2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:84
//   0x00CD1B60  Asura_Maths::IsPowerOf2  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:360
//   0x00CCF720  Asura_MemoryManagement_System::ShouldDumpFullInfoAtCheckpoint  c:\sourcecode\asura_root\asura\independent\core\asura_memorymanagement.h:171
//   0x00CD1580  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00CD1BB0  Asura_Maths::GetCeilPow2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:166
