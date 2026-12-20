#include "Core/Asura_Memheap.h"

#include "Core/Asura_Timers.h"
#include "Core/Memory/Asura_Mem.h"
#include "Debugging/Asura_Assert.h"
#include "Debugging/Asura_Logfile.h"















// match: 0x00CC6730
// Asura_MemHeap::Asura_MemHeap
Asura_MemHeap::Asura_MemHeap()
{
    InitData();


    Asura_Memheap_Core_Details xCoreDetails;
    SetCoreDetails(&xCoreDetails);
}
// match: 0x00CC6970
// Asura_MemHeap::Asura_MemHeap
Asura_MemHeap::Asura_MemHeap(void *pvMemory, const unsigned int uSize)
{
    InitData();


    Asura_Memheap_Core_Details xDetails;
    xDetails.m_uMaxPages = 1u;
    xDetails.m_uPageSize = 0u;

    SetCoreDetails(&xDetails);

    m_pcBaseMem = static_cast<char *>(pvMemory);
    m_uBaseMemSize = uSize;
}
// match: 0x00CC6A90
// Asura_MemHeap::Asura_MemHeap
Asura_MemHeap::Asura_MemHeap(const Asura_Memheap_Core_Details &xCoreDetails)
{
    InitData();
    SetCoreDetails(&xCoreDetails);
}























// match: 0x00CC6ED0
// Asura_MemHeap::MutexAcquire
void Asura_MemHeap::MutexAcquire() const
{
    if (m_bThreadSafetyEnabled) {
        m_xMutex.Lock();
    } else if (Asura_Thread_System::GetCurrentThreadID() != m_uCreationThread) {



        ASURA_ASSERT(m_bThreadSafetyWarningDisabled, "Asura_Memheap is being used by multiple threads, but thread safety is disabled");
    }
}
// match: 0x00CC6FC0
// Asura_MemHeap::MutexRelease
void Asura_MemHeap::MutexRelease() const
{
    if (m_bThreadSafetyEnabled) {
        m_xMutex.Unlock();
    }
}

// match: 0x00CC6B40
// Asura_MemHeap::SetCoreDetails
void Asura_MemHeap::SetCoreDetails(const Asura_Memheap_Core_Details *pxDetails)
{
    ASURA_ASSERT(pxDetails, "Cannot set Asura_Memheap core details, pointer is null");
    ASURA_ASSERT(!m_pxParent, "Cannot set Asura_Memheap core details, we are a subheap");
    if (pxDetails != NULL) {
        m_pfnAllocFunction = pxDetails->m_pfnAllocator;
        m_pfnTrimFunction = pxDetails->m_pfnTrimmer;
        SetPageSize(pxDetails->m_uPageSize);
        SetMaxPages(pxDetails->m_uMaxPages);
        SetTopPad(pxDetails->m_uPad);
        SetTrimThreshold(pxDetails->m_uTrim);
        if (pxDetails->m_bIsContiguous) {
            SetContiguous();

            return;
        }
        SetNoncontiguous();

    }
}























// match: 0x00CC6CE0
// Asura_MemHeap::SetPageSize
void Asura_MemHeap::SetPageSize(unsigned int uPageSize)
{
    m_xMallocState.m_uPagesize = uPageSize;
}
// match: 0x00CC6D30
// Asura_MemHeap::SetMaxPages
void Asura_MemHeap::SetMaxPages(unsigned int uMaxPages)
{
    m_xMallocState.m_uMaxPages = uMaxPages;
}
// match: 0x00CC6D80
// Asura_MemHeap::SetTrimThreshold
void Asura_MemHeap::SetTrimThreshold(unsigned int uThreshold)
{
    m_xMallocState.m_uTrimThresh = uThreshold;
}
// match: 0x00CC6DD0
// Asura_MemHeap::SetTopPad
void Asura_MemHeap::SetTopPad(unsigned int uPad)
{
    m_xMallocState.m_uTopPad = uPad;
}
// match: 0x00CC6E20
// Asura_MemHeap::GetFreeAllocatedSpace
unsigned int Asura_MemHeap::GetFreeAllocatedSpace() const
{
    unsigned int uRet;
    MutexAcquire();
    UpdateMallinfo();

    uRet = 0u;

    if (m_pcBaseMem != NULL && m_xMallinfo.m_uSystemMemCalls == 0u) {


        uRet = m_uBaseMemSize;

    } else {

        uRet = m_xMallinfo.m_uTotalFree;
    }

    MutexRelease();

    return uRet;
}
// match: 0x00CC7030
// Asura_MemHeap::~Asura_MemHeap
Asura_MemHeap::~Asura_MemHeap()
{
    void *pvMem;

    pvMem = m_xDefaultAllocs.GetHeadObject();
    while (pvMem != NULL) {

        Asura_Deallocate(pvMem, __FILE__, __LINE__);
        m_xDefaultAllocs.RemoveFromList(static_cast<char *>(pvMem));
        pvMem = m_xDefaultAllocs.GetHeadObject();
    }
}
// pdbx: overlap: the first line entry of Asura_MemHeap::InitData is line 209, but line 206 is the first free one
// match: 0x00CC7110
// Asura_MemHeap::InitData
void Asura_MemHeap::InitData()
{
    m_pcBaseMem = NULL;
    m_uBaseMemSize = 0u;
    m_pfnAllocFunction = NULL;
    m_pfnTrimFunction = NULL;
    m_pxParent = NULL;
    m_xDefaultAllocs.ClearList();
    m_bThreadSafetyEnabled = false;
    m_bThreadSafetyWarningDisabled = false;

    m_bUpdateMallinfo = true;

    m_uCreationThread = Asura_Thread_System::GetCurrentThreadID();
    MallocInitState();
}
// pdbx: overlap: the first line entry of Asura_MemHeap::SetFastchunks is line 233, but line 230 is the first free one
// match: 0x00CC9290
// Asura_MemHeap::SetFastchunks
void Asura_MemHeap::SetFastchunks()
{
    m_xMallocState.m_uMaxFastSize = m_xMallocState.m_uMaxFastSize | 3;
} // pdbx: the closing brace's line entry is line 235
// pdbx: overlap: the first line entry of Asura_MemHeap::HaveFastchunks is line 239, but line 237 is the first free one
// match: 0x00CC8520
// Asura_MemHeap::HaveFastchunks
bool Asura_MemHeap::HaveFastchunks() const
{
    if ((m_xMallocState.m_uMaxFastSize & 2) != 0) {
        return true;
    }
    return false;
}
// match: 0x00CC8570
// Asura_MemHeap::HaveAnyChunks
bool Asura_MemHeap::HaveAnyChunks() const
{
    if ((m_xMallocState.m_uMaxFastSize & 1) != 0) {
        return true;
    }
    return false;
}
// pdbx: overlap: the first line entry of Asura_MemHeap::SetAnyChunks is line 259, but line 257 is the first free one
// match: 0x00CC92E0
// Asura_MemHeap::SetAnyChunks
void Asura_MemHeap::SetAnyChunks()
{
    m_xMallocState.m_uMaxFastSize = m_xMallocState.m_uMaxFastSize | 1;
} // pdbx: the closing brace's line entry is line 261
// pdbx: overlap: the first line entry of Asura_MemHeap::ClearFastChunks is line 265, but line 264 is the first free one
// match: 0x00CC8D30
// Asura_MemHeap::ClearFastChunks
void Asura_MemHeap::ClearFastChunks()
{
    m_xMallocState.m_uMaxFastSize = m_xMallocState.m_uMaxFastSize & 0xFFFFFFFD;
} // pdbx: the closing brace's line entry is line 267
// pdbx: overlap: the first line entry of Asura_MemHeap::SetInuseBitAtOffset is line 271, but line 271 is the first free one
// match: 0x00CC76E0
// Asura_MemHeap::SetInuseBitAtOffset
void Asura_MemHeap::SetInuseBitAtOffset(Asura_Memheap_Malloc_Chunk *pChunk, unsigned int uOffset)
{
    Asura_Memheap_Malloc_Chunk *pOffsetChunk;
    pOffsetChunk = reinterpret_cast<Asura_Memheap_Malloc_Chunk *>(reinterpret_cast<char *>(pChunk) + uOffset); // RULE-EXCEPTION: R4, dlmalloc chunk offset
    pOffsetChunk->m_uSize = pOffsetChunk->m_uSize | 1;
}
// match: 0x00CC8D80
// Asura_MemHeap::GetInuseBitAtOffset
int Asura_MemHeap::GetInuseBitAtOffset(Asura_Memheap_Malloc_Chunk *pChunk, unsigned int uOffset) const
{
    Asura_Memheap_Malloc_Chunk *pOffsetChunk;
    pOffsetChunk = reinterpret_cast<Asura_Memheap_Malloc_Chunk *>(reinterpret_cast<char *>(pChunk) + uOffset); // RULE-EXCEPTION: R4, dlmalloc chunk offset
    return pOffsetChunk->m_uSize & 1;
}
// match: 0x00CC7740
// Asura_MemHeap::GetSizeFromRequest
unsigned int Asura_MemHeap::GetSizeFromRequest(unsigned int uRequest) const
{
    if (uRequest + 19 < 16u) {
        return 16u;
    } else {
        return (uRequest + 19) & 0xFFFFFFF0;
    }
}
// pdbx: overlap: the first line entry of Asura_MemHeap::SetMaxFast is line 298, but line 299 is the first free one
// match: 0x00CC8F10
// Asura_MemHeap::SetMaxFast
void Asura_MemHeap::SetMaxFast(unsigned int uSize)
{
    if (uSize == 0u) {
        m_xMallocState.m_uMaxFastSize = 8u;
        return;
    }
    m_xMallocState.m_uMaxFastSize = GetSizeFromRequest(uSize) | m_xMallocState.m_uMaxFastSize & 3;
} // pdbx: the closing brace's line entry is line 308
// pdbx: overlap: the first line entry of Asura_MemHeap::InSmallbinRange is line 312, but line 310 is the first free one
// match: 0x00CC85C0
// Asura_MemHeap::InSmallbinRange
bool Asura_MemHeap::InSmallbinRange(unsigned int uSize) const
{
    return uSize < 256u;
} // pdbx: the closing brace's line entry is line 314
// pdbx: overlap: the first line entry of Asura_MemHeap::ChunkInUse is line 318, but line 317 is the first free one
// match: 0x00CC9870
// Asura_MemHeap::ChunkInUse
bool Asura_MemHeap::ChunkInUse(Asura_Memheap_Malloc_Chunk *pChunk) const
{
    Asura_Memheap_Malloc_Chunk *pNextChunk;
    pNextChunk = reinterpret_cast<Asura_Memheap_Malloc_Chunk *>(reinterpret_cast<char *>(pChunk) + (pChunk->m_uSize & 0xFFFFFFFE)); // RULE-EXCEPTION: R4, dlmalloc chunk offset
    return pNextChunk->m_uSize & 1;
}
// pdbx: overlap: the first line entry of Asura_MemHeap::UnlinkChunk is line 325, but line 326 is the first free one
// match: 0x00CC8610
// Asura_MemHeap::UnlinkChunk
void Asura_MemHeap::UnlinkChunk(const Asura_Memheap_Malloc_Chunk *pxChunk)
{
    Asura_Memheap_Malloc_Chunk *pxNext;
    Asura_Memheap_Malloc_Chunk *pxPrev;
    pxNext = pxChunk->m_pxNextChunk;
    pxPrev = pxChunk->m_pxPrevChunk;
    pxNext->m_pxPrevChunk = pxPrev;
    pxPrev->m_pxNextChunk = pxNext;
} // pdbx: the closing brace's line entry is line 332
// pdbx: overlap: the first line entry of Asura_MemHeap::IsContiguous is line 336, but line 338 is the first free one
// match: 0x00CC71F0
// Asura_MemHeap::IsContiguous
bool Asura_MemHeap::IsContiguous() const
{
    return m_xMallocState.m_bContiguous;
} // pdbx: the closing brace's line entry is line 338
// match: 0x00CC7230
// Asura_MemHeap::SetNoncontiguous
void Asura_MemHeap::SetNoncontiguous()
{
    m_xMallocState.m_bContiguous = false;
























































    ASURA_ASSERT(false, "Non-contiguous memheaps not supported!");
}
// pdbx: overlap: the first line entry of Asura_MemHeap::SetContiguous is line 406, but line 405 is the first free one
// match: 0x00CC72F0
// Asura_MemHeap::SetContiguous
void Asura_MemHeap::SetContiguous()
{
    m_xMallocState.m_bContiguous = true;
} // pdbx: the closing brace's line entry is line 408














// match: 0x00CC77A0
// Asura_MemHeap::GetChunkFromMemory
Asura_Memheap_Malloc_Chunk *Asura_MemHeap::GetChunkFromMemory(void *pMem) const
{

    return reinterpret_cast<Asura_Memheap_Malloc_Chunk *>(static_cast<char *>(pMem) - 8); // RULE-EXCEPTION: R4, dlmalloc chunk header precedes user memory
}
// match: 0x00CC77E0
// Asura_MemHeap::GetMemoryFromChunk
void *Asura_MemHeap::GetMemoryFromChunk(void *pBase) const
{

    return static_cast<char *>(pBase) + 8;
}
// match: 0x00CC7820
// Asura_MemHeap::ChunkSize
unsigned int Asura_MemHeap::ChunkSize(const Asura_Memheap_Malloc_Chunk *pChunk) const
{
    return pChunk->m_uSize & 0xFFFFFFFE;
}
// match: 0x00CC8DD0
// Asura_MemHeap::PrevChunkInUse
bool Asura_MemHeap::PrevChunkInUse(Asura_Memheap_Malloc_Chunk *pChunk) const
{
    return pChunk->m_uSize & 1;
}
// match: 0x00CC8680
// Asura_MemHeap::BlockFromIndex
unsigned int Asura_MemHeap::BlockFromIndex(unsigned int u) const
{
    return u >> 5;
}
// match: 0x00CC86C0
// Asura_MemHeap::BitFromIndex
unsigned int Asura_MemHeap::BitFromIndex(unsigned int u) const
{
    return 1 << (u & 31);
}
// match: 0x00CC8710
// Asura_MemHeap::GetNextBin
Asura_Memheap_Malloc_Chunk *Asura_MemHeap::GetNextBin(Asura_Memheap_Malloc_Chunk *pxChunk) const
{
    return reinterpret_cast<Asura_Memheap_Malloc_Chunk *>(reinterpret_cast<char *>(pxChunk) + 8); // RULE-EXCEPTION: R4, dlmalloc bin stride
}
// match: 0x00CC8750
// Asura_MemHeap::GetBinAt
Asura_Memheap_Malloc_Chunk *Asura_MemHeap::GetBinAt(unsigned int uIndex)
{
    char *pcChunk = reinterpret_cast<char *>(&m_xMallocState.m_apxMemoryBins[uIndex * 2]) - 8; // RULE-EXCEPTION: R4, dlmalloc bin pointer pun
    return reinterpret_cast<Asura_Memheap_Malloc_Chunk *>(pcChunk); // RULE-EXCEPTION: R4, dlmalloc bin pointer pun
}
// match: 0x00CC9B10
// Asura_MemHeap::GetBinAt
const Asura_Memheap_Malloc_Chunk *Asura_MemHeap::GetBinAt(unsigned int uIndex) const
{
    const char *pcChunk = reinterpret_cast<const char *>(&m_xMallocState.m_apxMemoryBins[uIndex * 2]) - 8; // RULE-EXCEPTION: R4, dlmalloc bin pointer pun
    return reinterpret_cast<const Asura_Memheap_Malloc_Chunk *>(pcChunk); // RULE-EXCEPTION: R4, dlmalloc bin pointer pun
}






// match: 0x00CC7870
// Asura_MemHeap::GetChunkAtOffset
Asura_Memheap_Malloc_Chunk *Asura_MemHeap::GetChunkAtOffset(Asura_Memheap_Malloc_Chunk *pxChunk, unsigned int uOffset) const
{
    return reinterpret_cast<Asura_Memheap_Malloc_Chunk *>(reinterpret_cast<char *>(pxChunk) + uOffset); // RULE-EXCEPTION: R4, dlmalloc chunk offset
}
// pdbx: overlap: the first line entry of Asura_MemHeap::GetUnsortedChunks is line 496, but line 494 is the first free one
// match: 0x00CC87A0
// Asura_MemHeap::GetUnsortedChunks
Asura_Memheap_Malloc_Chunk *Asura_MemHeap::GetUnsortedChunks()
{
    return GetBinAt(1u);
} // pdbx: the closing brace's line entry is line 498





// match: 0x00CC78B0
// Asura_MemHeap::SetHeadSize
void Asura_MemHeap::SetHeadSize(Asura_Memheap_Malloc_Chunk *pxChunk, unsigned int uSize)
{
    pxChunk->m_uSize = pxChunk->m_uSize & 1 | uSize;
}
// match: 0x00CC7900
// Asura_MemHeap::SetHead
void Asura_MemHeap::SetHead(Asura_Memheap_Malloc_Chunk *pxChunk, unsigned int uSize)
{
    pxChunk->m_uSize = uSize;
}
// match: 0x00CC8800
// Asura_MemHeap::SetFoot
void Asura_MemHeap::SetFoot(Asura_Memheap_Malloc_Chunk *pxChunk, unsigned int uSize)
{
    reinterpret_cast<Asura_Memheap_Malloc_Chunk *>(reinterpret_cast<char *>(pxChunk) + uSize)->m_uPrevSize = uSize; // RULE-EXCEPTION: R4, dlmalloc footer
}
// match: 0x00CC8850
// Asura_MemHeap::MarkBin
void Asura_MemHeap::MarkBin(unsigned int u)
{
    m_xMallocState.m_uBinmap[BlockFromIndex(u)] |= BitFromIndex(u);
}






















// match: 0x00CC88E0
// Asura_MemHeap::GetLargebinIndex
unsigned int Asura_MemHeap::GetLargebinIndex(unsigned int uSize) const
{
    unsigned int x;
    unsigned int m;
    unsigned int n;
    if (uSize >> 8 >= 0x10000) {
        return 95u;
    }

    x = uSize >> 8;
    n = ((x - 256) >> 16) & 8;
    x = x << n;
    m = ((x - 4096) >> 16) & 4;
    n = n + m;
    x = x << m;
    m = ((x - 16384) >> 16) & 2;
    n = n + m;
    x = (x << m) >> 14;
    m = 13 - n + (~(x >> 1) & x);
    return 32u + (m << 2) + ((uSize >> (m + 6)) & 3);
}







// match: 0x00CC8A00
// Asura_MemHeap::GetFastbinIndex
unsigned int Asura_MemHeap::GetFastbinIndex(unsigned int uSize) const
{
    return (uSize >> 3) - 2;
}
// match: 0x00CC8A50
// Asura_MemHeap::GetSmallbinIndex
unsigned int Asura_MemHeap::GetSmallbinIndex(unsigned int uSize) const
{
    return uSize >> 3;
}
// match: 0x00CC7340
// Asura_MemHeap::Alloc
void *Asura_MemHeap::Alloc(unsigned int uBytes, unsigned int uAlignment)
{
    unsigned int uRequestSize;
    char *pcMem;
    Asura_Memheap_Malloc_Chunk *pxChunk;
    char *pcAlignMem;
    Asura_Memheap_Malloc_Chunk *pxNewChunk;
    unsigned int uNewSize;
    unsigned int uLeadSize;
    Asura_Memheap_Malloc_Chunk *pxRemainderChunk;
    unsigned int uRemainderSize;
    unsigned int uSize;
    MutexAcquire();


    m_xMallinfo.m_uRequestedAllocations = m_xMallinfo.m_uRequestedAllocations + 1;
    m_bUpdateMallinfo = true;


    if (uAlignment <= 16u) {

        void *pRet = Alloc(uBytes);
        MutexRelease();
        return pRet;
    }


    if (uAlignment < 16u) {

        uAlignment = 16u;
    }


    if ((uAlignment & (uAlignment - 1)) != 0) {
        unsigned int uAdjust = 32u;
        while (uAdjust < uAlignment) {

            uAdjust = uAdjust << 1;
        }
        uAlignment = uAdjust;
    }


    uRequestSize = GetSizeFromRequest(uBytes);






    m_xMallinfo.m_uRequestedAllocations = m_xMallinfo.m_uRequestedAllocations - 1;
    m_bUpdateMallinfo = true;

    pcMem = static_cast<char *>(Alloc(uRequestSize + uAlignment + 16));
    if (pcMem == NULL) {
        MutexRelease();
        return NULL;
    }
    pxChunk = GetChunkFromMemory(pcMem);

    if (reinterpret_cast<unsigned int>(pcMem) % uAlignment) { // RULE-EXCEPTION: R4, dlmalloc alignment check
        void *pArg = reinterpret_cast<void *>((reinterpret_cast<unsigned int>(pcMem) + uAlignment - 1) & -static_cast<int>(uAlignment)); // RULE-EXCEPTION: R4, dlmalloc alignment
        pcAlignMem = reinterpret_cast<char *>(GetChunkFromMemory(pArg)); // RULE-EXCEPTION: R4, dlmalloc chunk pointer arithmetic
        if (static_cast<unsigned int>(pcAlignMem - reinterpret_cast<char *>(pxChunk)) < 16u) { // RULE-EXCEPTION: R4, dlmalloc chunk pointer arithmetic
            pcAlignMem = pcAlignMem + uAlignment;
        }
        pxNewChunk = reinterpret_cast<Asura_Memheap_Malloc_Chunk *>(pcAlignMem); // RULE-EXCEPTION: R4, dlmalloc chunk pointer arithmetic
        uLeadSize = pcAlignMem - reinterpret_cast<char *>(pxChunk); // RULE-EXCEPTION: R4, dlmalloc chunk pointer arithmetic
        uNewSize = ChunkSize(pxChunk) - uLeadSize;


        SetHead(pxNewChunk, uNewSize | 1);
        SetInuseBitAtOffset(pxNewChunk, uNewSize);
        SetHeadSize(pxChunk, uLeadSize);

        Free(GetMemoryFromChunk(pxChunk));

        pxChunk = pxNewChunk;


















        ASURA_ASSERT(uNewSize >= uRequestSize && ((reinterpret_cast<uintptr_t>(GetMemoryFromChunk(pxChunk))) % uAlignment) == 0, "[Asura_Memheap Internal Checks] Alignment incorrect"); // RULE-EXCEPTION: R4, dlmalloc alignment check
    }


    uSize = ChunkSize(pxChunk);
    if (uSize > uRequestSize + 16) {

        uRemainderSize = uSize - uRequestSize;
        pxRemainderChunk = GetChunkAtOffset(pxChunk, uRequestSize);
        SetHead(pxRemainderChunk, uRemainderSize | 1);
        SetHeadSize(pxChunk, uRequestSize);
        Free(GetMemoryFromChunk(pxRemainderChunk));
    }





    void *pRet = GetMemoryFromChunk(pxChunk);

    MutexRelease();
    return pRet;
}
// match: 0x00CC7950
// Asura_MemHeap::Alloc
void *Asura_MemHeap::Alloc(unsigned int uBytes)
{
    unsigned int uRequestSize;
    unsigned int uBinIndex;
    Asura_Memheap_Malloc_Chunk *pxBinChunk;
    Asura_Memheap_Malloc_Chunk **ppxFastbinChunk;
    Asura_Memheap_Malloc_Chunk *pxSelectedChunk;
    unsigned int uSelectedSize;
    int uSelectedIndex;
    Asura_Memheap_Malloc_Chunk *pxRemainderChunk;
    unsigned int uRemainderSize;
    unsigned int uBlock;
    unsigned int uBit;
    unsigned int uMapWord;
    Asura_Memheap_Malloc_Chunk *pxNext;
    Asura_Memheap_Malloc_Chunk *pxPrev;










    MutexAcquire();





    m_xMallinfo.m_uRequestedAllocations = m_xMallinfo.m_uRequestedAllocations + 1;
    m_bUpdateMallinfo = true;

    uRequestSize = GetSizeFromRequest(uBytes);


    if (HaveAnyChunks()) {


        if (uRequestSize <= m_xMallocState.m_uMaxFastSize) {
            ppxFastbinChunk = &m_xMallocState.m_apxFastbins[GetFastbinIndex(uRequestSize)];
            pxSelectedChunk = *ppxFastbinChunk;
            if (pxSelectedChunk != NULL) {
                *ppxFastbinChunk = pxSelectedChunk->m_pxNextChunk;


                MutexRelease();
                return GetMemoryFromChunk(pxSelectedChunk);
            }
        }







        if (InSmallbinRange(uRequestSize)) {

            uBinIndex = GetSmallbinIndex(uRequestSize);
            pxBinChunk = GetBinAt(uBinIndex);

            if ((pxSelectedChunk = pxBinChunk->m_pxPrevChunk) != pxBinChunk) {
                pxPrev = pxSelectedChunk->m_pxPrevChunk;
                SetInuseBitAtOffset(pxSelectedChunk, uRequestSize);
                pxBinChunk->m_pxPrevChunk = pxPrev;
                pxPrev->m_pxNextChunk = pxBinChunk;




                MutexRelease();
                return GetMemoryFromChunk(pxSelectedChunk);
            }













        } else {

            uBinIndex = GetLargebinIndex(uRequestSize);
            if (HaveFastchunks()) {

                MallocConsolidate();
            }
        }







        while ((pxSelectedChunk = GetUnsortedChunks()->m_pxPrevChunk) != GetUnsortedChunks()) {
            pxPrev = pxSelectedChunk->m_pxPrevChunk;
            uSelectedSize = ChunkSize(pxSelectedChunk);









            if (InSmallbinRange(uRequestSize) && pxPrev == GetUnsortedChunks() && pxSelectedChunk == m_xMallocState.m_pxRemainderChunk && uSelectedSize > uRequestSize + 16) {


                uRemainderSize = uSelectedSize - uRequestSize;
                pxRemainderChunk = GetChunkAtOffset(pxSelectedChunk, uRequestSize);
                GetUnsortedChunks()->m_pxPrevChunk = GetUnsortedChunks()->m_pxNextChunk = pxRemainderChunk;
                m_xMallocState.m_pxRemainderChunk = pxRemainderChunk;
                pxRemainderChunk->m_pxPrevChunk = pxRemainderChunk->m_pxNextChunk = GetUnsortedChunks();
                SetHead(pxSelectedChunk, uRequestSize | 1);
                SetHead(pxRemainderChunk, uRemainderSize | 1);
                SetFoot(pxRemainderChunk, uRemainderSize);

                MutexRelease();
                return GetMemoryFromChunk(pxSelectedChunk);
            }

            GetUnsortedChunks()->m_pxPrevChunk = pxPrev;
            if (pxPrev != NULL) {
                pxPrev->m_pxNextChunk = GetUnsortedChunks();
            }


            if (uSelectedSize == uRequestSize) {

                SetInuseBitAtOffset(pxSelectedChunk, uSelectedSize);



                MutexRelease();
                return GetMemoryFromChunk(pxSelectedChunk);
            }


            if (InSmallbinRange(uSelectedSize)) {

                uSelectedIndex = GetSmallbinIndex(uSelectedSize);
                pxPrev = GetBinAt(uSelectedIndex);
                pxNext = pxPrev->m_pxNextChunk;

            } else {

                uSelectedIndex = GetLargebinIndex(uSelectedSize);
                pxPrev = GetBinAt(uSelectedIndex);
                pxNext = pxPrev->m_pxNextChunk;

                if (pxNext != pxPrev) {


                    if (uSelectedSize < pxPrev->m_pxPrevChunk->m_uSize) {

                        pxNext = pxPrev;
                        pxPrev = pxPrev->m_pxPrevChunk;
                    } else if (uSelectedSize >= 256u) {




                        uSelectedSize = uSelectedSize | 1;
                        while (uSelectedSize < pxNext->m_uSize) {

                            pxNext = pxNext->m_pxNextChunk;
                        }
                        pxPrev = pxNext->m_pxPrevChunk;
                    }

                }
            }
            MarkBin(uSelectedIndex);
            pxSelectedChunk->m_pxPrevChunk = pxPrev;
            pxSelectedChunk->m_pxNextChunk = pxNext;
            pxNext->m_pxPrevChunk = pxSelectedChunk;
            pxPrev->m_pxNextChunk = pxSelectedChunk;
        }






        if (!InSmallbinRange(uRequestSize)) {

            pxBinChunk = GetBinAt(uBinIndex);

            pxSelectedChunk = pxBinChunk->m_pxPrevChunk;
            for (; pxSelectedChunk != pxBinChunk; pxSelectedChunk = pxSelectedChunk->m_pxPrevChunk) {
                uSelectedSize = ChunkSize(pxSelectedChunk);

                if (uSelectedSize >= uRequestSize) {

                    uRemainderSize = uSelectedSize - uRequestSize;
                    UnlinkChunk(pxSelectedChunk);


                    if (uRemainderSize < 16u) {

                        SetInuseBitAtOffset(pxSelectedChunk, uSelectedSize);



                        MutexRelease();
                        return GetMemoryFromChunk(pxSelectedChunk);


                    } else {

                        pxRemainderChunk = GetChunkAtOffset(pxSelectedChunk, uRequestSize);
                        GetUnsortedChunks()->m_pxPrevChunk = GetUnsortedChunks()->m_pxNextChunk = pxRemainderChunk;
                        pxRemainderChunk->m_pxPrevChunk = pxRemainderChunk->m_pxNextChunk = GetUnsortedChunks();
                        SetHead(pxSelectedChunk, uRequestSize | 1);
                        SetHead(pxRemainderChunk, uRemainderSize | 1);
                        SetFoot(pxRemainderChunk, uRemainderSize);
                        MutexRelease();
                        return GetMemoryFromChunk(pxSelectedChunk);
                    }
                }
            }
        }






        uBinIndex = uBinIndex + 1;
        pxBinChunk = GetBinAt(uBinIndex);
        uBlock = BlockFromIndex(uBinIndex);
        uMapWord = m_xMallocState.m_uBinmap[uBlock];
        uBit = BitFromIndex(uBinIndex);

        while (true) {


            if (uBit > uMapWord || uBit == 0u) {
                bool bFullBreak = false;
                do {
                    if (++uBlock >= 3u) {
                        bFullBreak = true;
                        break;
                    }
                } while ((uMapWord = m_xMallocState.m_uBinmap[uBlock]) == 0u);
                if (bFullBreak) {
                    break;
                }

                pxBinChunk = GetBinAt(uBlock << 5);
                uBit = 1u;
            }


            while ((uBit & uMapWord) == 0u) {
                pxBinChunk = GetNextBin(pxBinChunk);
                uBit = uBit << 1;


























                ASURA_ASSERT(uBit != 0, "[Asura_Memheap Internal Checks] No bins left");
            }


            pxSelectedChunk = pxBinChunk->m_pxPrevChunk;


            if (pxSelectedChunk == pxBinChunk) {

                m_xMallocState.m_uBinmap[uBlock] = uMapWord &= ~uBit;
                pxBinChunk = GetNextBin(pxBinChunk);
                uBit = uBit << 1;

            } else {

                uSelectedSize = ChunkSize(pxSelectedChunk);



                ASURA_ASSERT(uSelectedSize >= uRequestSize, "[Asura_Memheap Internal Checks] Chunk is too small");

                uRemainderSize = uSelectedSize - uRequestSize;


                pxPrev = pxSelectedChunk->m_pxPrevChunk;
                pxBinChunk->m_pxPrevChunk = pxPrev;
                pxPrev->m_pxNextChunk = pxBinChunk;


                if (uRemainderSize < 16u) {

                    SetInuseBitAtOffset(pxSelectedChunk, uSelectedSize);



                    MutexRelease();
                    return GetMemoryFromChunk(pxSelectedChunk);



                } else {

                    pxRemainderChunk = GetChunkAtOffset(pxSelectedChunk, uRequestSize);

                    GetUnsortedChunks()->m_pxPrevChunk = GetUnsortedChunks()->m_pxNextChunk = pxRemainderChunk;
                    pxRemainderChunk->m_pxPrevChunk = pxRemainderChunk->m_pxNextChunk = GetUnsortedChunks();
                    if (InSmallbinRange(uRequestSize)) {
                        m_xMallocState.m_pxRemainderChunk = pxRemainderChunk;
                    }
                    SetHead(pxSelectedChunk, uRequestSize | 1);
                    SetHead(pxRemainderChunk, uRemainderSize | 1);
                    SetFoot(pxRemainderChunk, uRemainderSize);

                    MutexRelease();
                    return GetMemoryFromChunk(pxSelectedChunk);
                }
            }
        }
    } else if (m_xMallocState.m_uMaxFastSize == 0u) {

        MallocConsolidate();
    }
















    pxSelectedChunk = m_xMallocState.m_pxTopChunk;
    uSelectedSize = ChunkSize(pxSelectedChunk);

    if (uSelectedSize >= uRequestSize + 16) {

        uRemainderSize = uSelectedSize - uRequestSize;
        pxRemainderChunk = GetChunkAtOffset(pxSelectedChunk, uRequestSize);
        m_xMallocState.m_pxTopChunk = pxRemainderChunk;
        SetHead(pxSelectedChunk, uRequestSize | 1);
        SetHead(pxRemainderChunk, uRemainderSize | 1);




        MutexRelease();
        return GetMemoryFromChunk(pxSelectedChunk);
    }


    void *pvMem = SystemAlloc(uRequestSize);
    MutexRelease();
    return pvMem;
}






// pdbx: overlap: the first line entry of Asura_MemHeap::MallocConsolidate is line 1121, but line 1121 is the first free one
// match: 0x00CC8A90
// Asura_MemHeap::MallocConsolidate
void Asura_MemHeap::MallocConsolidate()
{
    Asura_Memheap_Malloc_Chunk **ppxFastbinChunk;
    Asura_Memheap_Malloc_Chunk **ppxLastFastbinChunk;
    Asura_Memheap_Malloc_Chunk *pxCurrentChunk;
    Asura_Memheap_Malloc_Chunk *pxPendingChunk;
    Asura_Memheap_Malloc_Chunk *pxUnsortedChunk;
    Asura_Memheap_Malloc_Chunk *pxFirstUnsortedChunk;
    Asura_Memheap_Malloc_Chunk *pxNextChunk;
    unsigned int uSize;
    unsigned int uNextSize;
    unsigned int uPrevSize;
    int iNextInUse;
    ClearFastChunks();
    pxUnsortedChunk = GetUnsortedChunks();





    ppxLastFastbinChunk = &m_xMallocState.m_apxFastbins[GetFastbinIndex(m_xMallocState.m_uMaxFastSize)];
    ppxFastbinChunk = &m_xMallocState.m_apxFastbins[0];
    do {
        if ((pxCurrentChunk = *ppxFastbinChunk) != NULL) {
            *ppxFastbinChunk = NULL;






            do {
                pxPendingChunk = pxCurrentChunk->m_pxNextChunk;


                uSize = pxCurrentChunk->m_uSize & 0xFFFFFFFE;
                pxNextChunk = GetChunkAtOffset(pxCurrentChunk, uSize);
                uNextSize = ChunkSize(pxNextChunk);

                if (!PrevChunkInUse(pxCurrentChunk)) {

                    uPrevSize = pxCurrentChunk->m_uPrevSize;
                    uSize = uSize + uPrevSize;
                    pxCurrentChunk = GetChunkAtOffset(pxCurrentChunk, -static_cast<int>(uPrevSize));
                    UnlinkChunk(pxCurrentChunk);
                }

                if (pxNextChunk != m_xMallocState.m_pxTopChunk) {

                    iNextInUse = GetInuseBitAtOffset(pxNextChunk, uNextSize);
                    SetHead(pxNextChunk, uNextSize);

                    if (iNextInUse == 0) {

                        uSize = uSize + uNextSize;
                        UnlinkChunk(pxNextChunk);
                    }

                    pxFirstUnsortedChunk = pxUnsortedChunk->m_pxNextChunk;
                    pxUnsortedChunk->m_pxNextChunk = pxCurrentChunk;
                    pxFirstUnsortedChunk->m_pxPrevChunk = pxCurrentChunk;

                    SetHead(pxCurrentChunk, uSize | 1);
                    pxCurrentChunk->m_pxPrevChunk = pxUnsortedChunk;
                    pxCurrentChunk->m_pxNextChunk = pxFirstUnsortedChunk;
                    SetFoot(pxCurrentChunk, uSize);

                } else {

                    uSize = uSize + uNextSize;
                    SetHead(pxCurrentChunk, uSize | 1);
                    m_xMallocState.m_pxTopChunk = pxCurrentChunk;
                }

            } while ((pxCurrentChunk = pxPendingChunk) != NULL);
        }
    } while (ppxFastbinChunk++ != ppxLastFastbinChunk);
}






// pdbx: overlap: the first line entry of Asura_MemHeap::MallocInitState is line 1208, but line 1206 is the first free one
// match: 0x00CC8E20
// Asura_MemHeap::MallocInitState
void Asura_MemHeap::MallocInitState()
{
    Asura_Memheap_Malloc_Chunk *pBinChunk;
    unsigned int u;
    u = 1u;
    for (; u < 96u; u = u + 1) {
        pBinChunk = GetBinAt(u);
        pBinChunk->m_pxNextChunk = pBinChunk;
        pBinChunk->m_pxPrevChunk = pBinChunk;
    }
    m_xMallocState.m_uTopPad = 0u;
    m_xMallocState.m_uTrimThresh = 0x40000;
    SetMaxFast(64u);

    m_xMallocState.m_pxTopChunk = GetUnsortedChunks();
    m_xMallocState.m_uPagesize = 4096u;
    m_xMallocState.m_uMaxPages = 0u;
}

// pdbx: overlap: the first line entry of Asura_MemHeap::Free is line 1230, but line 1227 is the first free one
// match: 0x00CC8FA0
// Asura_MemHeap::Free
void Asura_MemHeap::Free(void *pMem)
{
    // pdbx: partial lift (2 of 174 instructions unrecognised)
    Asura_Memheap_Malloc_Chunk *pxMemChunk;
    unsigned int uMemChunkSize;
    Asura_Memheap_Malloc_Chunk **pxFastbinChunk;
    Asura_Memheap_Malloc_Chunk *pxPendingChunk;
    unsigned int uPendingChunkSize;
    int iPendingChunkUsed;
    unsigned int uPrevChunkSize;
    Asura_Memheap_Malloc_Chunk *pxPrevChunk;
    Asura_Memheap_Malloc_Chunk *pxNextChunk;
    MutexAcquire();
    if (pMem != NULL) {
        m_bUpdateMallinfo = true;

        pxMemChunk = GetChunkFromMemory(pMem);
        uMemChunkSize = ChunkSize(pxMemChunk);







        if (uMemChunkSize <= m_xMallocState.m_uMaxFastSize) {

            SetFastchunks();
            pxFastbinChunk = &m_xMallocState.m_apxFastbins[GetFastbinIndex(uMemChunkSize)];
            pxMemChunk->m_pxNextChunk = *pxFastbinChunk;
            *pxFastbinChunk = pxMemChunk;
        } else {

            SetAnyChunks();

            pxPendingChunk = GetChunkAtOffset(pxMemChunk, uMemChunkSize);
            uPendingChunkSize = ChunkSize(pxPendingChunk);


            if (!PrevChunkInUse(pxMemChunk)) {

                uPrevChunkSize = pxMemChunk->m_uPrevSize;
                uMemChunkSize = uMemChunkSize + uPrevChunkSize;
                pxMemChunk = GetChunkAtOffset(pxMemChunk, -static_cast<int>(uPrevChunkSize));
                UnlinkChunk(pxMemChunk);
            }

            if (pxPendingChunk != m_xMallocState.m_pxTopChunk) {


                iPendingChunkUsed = GetInuseBitAtOffset(pxPendingChunk, uPendingChunkSize);
                SetHead(pxPendingChunk, uPendingChunkSize);


                if (iPendingChunkUsed == 0) {

                    UnlinkChunk(pxPendingChunk);
                    uMemChunkSize = uMemChunkSize + uPendingChunkSize;
                }







                pxPrevChunk = GetUnsortedChunks();
                pxNextChunk = pxPrevChunk->m_pxNextChunk;
                pxMemChunk->m_pxPrevChunk = pxPrevChunk;
                pxMemChunk->m_pxNextChunk = pxNextChunk;
                pxPrevChunk->m_pxNextChunk = pxMemChunk;
                pxNextChunk->m_pxPrevChunk = pxMemChunk;

                SetHead(pxMemChunk, uMemChunkSize | 1);
                SetFoot(pxMemChunk, uMemChunkSize);





            } else {

                uMemChunkSize = uMemChunkSize + uPendingChunkSize;
                SetHead(pxMemChunk, uMemChunkSize | 1);
                m_xMallocState.m_pxTopChunk = pxMemChunk;
            }















            if (uMemChunkSize >= 0x20000) {

                if (HaveFastchunks()) {

                    MallocConsolidate();
                }


                if (m_pfnTrimFunction != NULL) {

                    if (ChunkSize(m_xMallocState.m_pxTopChunk) >= m_xMallocState.m_uTrimThresh) {

                        SystemTrim(m_xMallocState.m_uTopPad);
                    }
                }
            }
        }
    }




    MutexRelease();
}



// match: 0x00CC9330
// Asura_MemHeap::Realloc
void *Asura_MemHeap::Realloc(void *pvMemory, unsigned int uBytes)
{
    unsigned int uNumBytes;
    Asura_Memheap_Malloc_Chunk *pxOldChunk;
    unsigned int uOldSize;
    Asura_Memheap_Malloc_Chunk *pxNewChunk;
    unsigned int uNewSize;
    void *pNewMem;
    Asura_Memheap_Malloc_Chunk *pxNextChunk;
    Asura_Memheap_Malloc_Chunk *pxRemainderChunk;
    unsigned int uRemainderSize;









    if (pvMemory == NULL) {

        return Alloc(uBytes);
    }

    uNumBytes = GetSizeFromRequest(uBytes);

    pxOldChunk = GetChunkFromMemory(pvMemory);
    uOldSize = ChunkSize(pxOldChunk);





    if (uOldSize >= uNumBytes) {


        pxNewChunk = pxOldChunk;
        uNewSize = uOldSize;

    } else {

        pxNextChunk = GetChunkAtOffset(pxOldChunk, uOldSize);


        if (pxNextChunk == m_xMallocState.m_pxTopChunk && (uNewSize = ChunkSize(pxNextChunk) + uOldSize) >= uNumBytes + 16) {
            SetHeadSize(pxOldChunk, uNumBytes);
            m_xMallocState.m_pxTopChunk = GetChunkAtOffset(pxOldChunk, uNumBytes);
            SetHead(m_xMallocState.m_pxTopChunk, (uNewSize - uNumBytes) | 1);
            return GetMemoryFromChunk(pxOldChunk);
        } else if (pxNextChunk != m_xMallocState.m_pxTopChunk && !ChunkInUse(pxNextChunk) && (uNewSize = ChunkSize(pxNextChunk) + uOldSize) >= uNumBytes) {
            pxNewChunk = pxOldChunk;
            UnlinkChunk(pxNextChunk);
        } else {


            pNewMem = Alloc(uNumBytes - 15);
            if (pNewMem == NULL) {

                return NULL;
            }

            pxNewChunk = GetChunkFromMemory(pNewMem);
            uNewSize = ChunkSize(pxNewChunk);


            if (pxNewChunk == pxNextChunk) {

                uNewSize = uNewSize + uOldSize;
                pxNewChunk = pxOldChunk;

            } else {





                unsigned int uCopySize = uOldSize - 4;
                unsigned int *pxSource = static_cast<unsigned int *>(pvMemory);
                unsigned int *pxDest = static_cast<unsigned int *>(pNewMem);

                unsigned int uCopies = uCopySize >> 2;











                ASURA_ASSERT(uCopies >= 3, "Asura_Memheap: expected to copy more data than this in realloc");

                if (uCopies > 9u) {

                    Asura_Mem::Copy(pxDest, pxSource, uCopySize);

                } else {

                    *pxDest = *pxSource;
                    pxDest[1] = pxSource[1];
                    pxDest[2] = pxSource[2];
                    if (uCopies > 4u) {

                        pxDest[3] = pxSource[3];
                        pxDest[4] = pxSource[4];
                        if (uCopies > 6u) {

                            pxDest[5] = pxSource[5];
                            pxDest[6] = pxSource[6];
                            if (uCopies > 8u) {

                                pxDest[7] = pxSource[7];
                                pxDest[8] = pxSource[8];
                            }
                        }
                    }
                }

                Free(pvMemory);



                return GetMemoryFromChunk(pxNewChunk);
            }
        }
    }


    ASURA_ASSERT(uNewSize >= uNumBytes, "Padded request size should be at least as big as requested memory size");

    uRemainderSize = uNewSize - uNumBytes;

    if (uRemainderSize < 16u) {


        SetHeadSize(pxNewChunk, uNewSize);
        SetInuseBitAtOffset(pxNewChunk, uNewSize);

    } else {


        pxRemainderChunk = GetChunkAtOffset(pxNewChunk, uNumBytes);
        SetHeadSize(pxNewChunk, uNumBytes);
        SetHead(pxRemainderChunk, uRemainderSize | 1);

        SetInuseBitAtOffset(pxRemainderChunk, uRemainderSize);
        Free(GetMemoryFromChunk(pxRemainderChunk));
    }



    return GetMemoryFromChunk(pxNewChunk);
}
// pdbx: overlap: the first line entry of Asura_MemHeap::UpdateMallinfo is line 1519, but line 1521 is the first free one
// match: 0x00CC98D0
// Asura_MemHeap::UpdateMallinfo
void Asura_MemHeap::UpdateMallinfo() const
{
    const Asura_Memheap_Malloc_Chunk *pxBaseChunk;
    const Asura_Memheap_Malloc_Chunk *pxChunk;
    unsigned int uAvailable;
    unsigned int uFastAvailable;
    unsigned int uNumBlocks;
    unsigned int uNumFastBlocks;
    if (!m_bUpdateMallinfo) {
        return;
    }
    if (m_xMallocState.m_pxTopChunk == NULL) {
        return;
    }

    uAvailable = ChunkSize(m_xMallocState.m_pxTopChunk);
    uNumBlocks = 1u;

    uNumFastBlocks = 0u;
    uFastAvailable = 0u;

    for (unsigned int u = 0u; u < 10u; u++) {
        pxChunk = m_xMallocState.m_apxFastbins[u];
        for (; pxChunk != NULL; pxChunk = pxChunk->m_pxNextChunk) {
            uNumFastBlocks = uNumFastBlocks + 1;
            uFastAvailable = ChunkSize(pxChunk) + uFastAvailable;
        }
    }

    uAvailable = uAvailable + uFastAvailable;

    for (unsigned int u = 1u; u < 96u; u++) {
        pxBaseChunk = GetBinAt(u);
        pxChunk = pxBaseChunk->m_pxPrevChunk;
        for (; pxChunk != pxBaseChunk; pxChunk = pxChunk->m_pxPrevChunk) {
            uNumBlocks = uNumBlocks + 1;
            uAvailable = ChunkSize(pxChunk) + uAvailable;
        }
    }

    m_xMallinfo.m_uFastbinBlocks = uNumFastBlocks;
    m_xMallinfo.m_uFreeChunks = uNumBlocks;
    m_xMallinfo.m_uTotalFree = uAvailable;
    m_xMallinfo.m_uTotalAllocated = m_xMallocState.m_uSystemAllocated - uAvailable;
    m_xMallinfo.m_uSystemAllocated = m_xMallocState.m_uSystemAllocated;
    m_xMallinfo.m_uSpaceInFreeFast = uFastAvailable;
    m_xMallinfo.m_uKeepCost = ChunkSize(m_xMallocState.m_pxTopChunk);
    m_xMallinfo.m_uMaxSystemAllocated = m_xMallocState.m_uMaxSystemAllocated;

    m_bUpdateMallinfo = false;
}















// match: 0x00CC9B60
// Asura_MemHeap::GetMallocInfo
Asura_MallocInfo Asura_MemHeap::GetMallocInfo() const
{



    Asura_MallocInfo xMallInfoCopy;

    MutexAcquire();

    UpdateMallinfo();
    xMallInfoCopy = m_xMallinfo;

    MutexRelease();

    return xMallInfoCopy;
}
// match: 0x00CC9C40
// Asura_MemHeap::PrintMallocInfo
void Asura_MemHeap::PrintMallocInfo() const
{
    int iUsedPercent;
    MutexAcquire();
    UpdateMallinfo();
    iUsedPercent = 0;
    if (m_xMallinfo.m_uSystemAllocated != 0u && m_xMallinfo.m_uTotalAllocated != 0u) {
        iUsedPercent = static_cast<int>((100.0f / static_cast<float>(m_xMallinfo.m_uSystemAllocated)) * static_cast<float>(m_xMallinfo.m_uTotalAllocated));
    }
    __Asura_OutputToDebugger("Asura_Memheap snapshot\n");
    __Asura_OutputToDebugger("Free chunks: %d\n", m_xMallinfo.m_uFreeChunks);
    __Asura_OutputToDebugger("Fastbin blocks: %d\n", m_xMallinfo.m_uFastbinBlocks);
    __Asura_OutputToDebugger("Space availible in freed fastbin blocks:%d\n", m_xMallinfo.m_uSpaceInFreeFast);
    __Asura_OutputToDebugger("Total used space: %d of %d (%d percent)\n", m_xMallinfo.m_uTotalAllocated, m_xMallinfo.m_uSystemAllocated, iUsedPercent);
    __Asura_OutputToDebugger("available free space: %d\n", m_xMallinfo.m_uTotalFree);
    __Asura_OutputToDebugger("Topmost, releasable space: %d\n", m_xMallinfo.m_uKeepCost);

    MutexRelease();
}































































































































































































































































// match: 0x00CC9E00
// Asura_MemHeap::SystemAlloc
void *Asura_MemHeap::SystemAlloc(unsigned int uBytes)
{
    Asura_Memheap_Malloc_Chunk *pOldTopChunk;
    unsigned int uOldTopSize;
    char *pcOldEndAddress;
    unsigned int uSize;
    char *pcMem;
    unsigned int uCorrection;
    char *pcSecondMem;
    unsigned int uFrontMisalign;
    unsigned int uEndMisalign;
    char *pcAlignedMem;
    Asura_Memheap_Malloc_Chunk *pxChunk;
    Asura_Memheap_Malloc_Chunk *pxRemainderChunk;
    unsigned int uRemainderSize;
    unsigned int uSum;
    unsigned int uPageMask;






    uPageMask = m_xMallocState.m_uPagesize - 1;







    if (HaveFastchunks()) {



        ASURA_ASSERT(InSmallbinRange(uBytes), "[Asura_Memheap Internal Checks] have fastchunks but not in smallbin range");
        MallocConsolidate();
        return Alloc(uBytes - 15);
    }



    pOldTopChunk = m_xMallocState.m_pxTopChunk;
    uOldTopSize = ChunkSize(pOldTopChunk);
    pcOldEndAddress = reinterpret_cast<char *>(GetChunkAtOffset(pOldTopChunk, uOldTopSize)); // RULE-EXCEPTION: R4, dlmalloc chunk pointer arithmetic

    pcMem = NULL;
    pcSecondMem = NULL;




    ASURA_ASSERT((pOldTopChunk == GetUnsortedChunks() && uOldTopSize == 0) || (uOldTopSize >= uASURA_MEMHEAP_MINSIZE && PrevChunkInUse(pOldTopChunk)), "[Asura_Memheap Internal Checks] Unexpected size");


    ASURA_ASSERT(uOldTopSize < uBytes + uASURA_MEMHEAP_MINSIZE, "[Asura_Memheap Internal Checks] not enough current space to satisfy request");


    ASURA_ASSERT(!HaveFastchunks(), "[Asura_Memheap Internal Checks] fastbins not consolidated");



    uSize = uBytes + m_xMallocState.m_uTopPad + 16;




    if (IsContiguous()) {

        uSize = uSize - uOldTopSize;
    }






    if (m_pcBaseMem == NULL) {

        uSize = (uSize + uPageMask) & ~uPageMask;

    } else {

        uSize = m_uBaseMemSize;
    }

    pcMem = static_cast<char *>(MoreMemory(uSize));

    if (pcMem != NULL) {

        m_xMallocState.m_uSystemAllocated = m_xMallocState.m_uSystemAllocated + uSize;



        if (pcMem == pcOldEndAddress && pcSecondMem == NULL) {

            SetHead(pOldTopChunk, (uSize + uOldTopSize) | 1);

        } else {


















            uFrontMisalign = 0u;
            uEndMisalign = 0u;
            uCorrection = 0u;
            pcAlignedMem = pcMem;







            if (IsContiguous() && uOldTopSize != 0u && pcMem < pcOldEndAddress) {

                SetNoncontiguous();
            }


            if (IsContiguous()) {




                if (uOldTopSize != 0u) {

                    m_xMallocState.m_uSystemAllocated = pcMem - pcOldEndAddress + m_xMallocState.m_uSystemAllocated;
                }



                uFrontMisalign = reinterpret_cast<unsigned int>(GetMemoryFromChunk(pcMem)) & 15; // RULE-EXCEPTION: R4, dlmalloc alignment
                if (uFrontMisalign > 0u) {







                    uCorrection = 16 - uFrontMisalign;
                    pcAlignedMem = pcAlignedMem + uCorrection;
                }







                uCorrection = uCorrection + uOldTopSize;


                uEndMisalign = reinterpret_cast<unsigned int>(pcMem + uSize + uCorrection); // RULE-EXCEPTION: R4, dlmalloc alignment
                uCorrection = (((uEndMisalign + uPageMask) & ~uPageMask) - uEndMisalign) + uCorrection;

                pcSecondMem = static_cast<char *>(MoreMemory(uCorrection));

                if (pcSecondMem == NULL) {
                    uCorrection = 0u;
                    pcSecondMem = static_cast<char *>(MoreMemory(0u));

                    if (pcSecondMem != NULL) {

                        m_xMallocState.m_uSystemAllocated = pcSecondMem - pcMem - uSize + m_xMallocState.m_uSystemAllocated;
                    }
                } else if (pcSecondMem < pcMem) {












                    pcSecondMem = pcMem + uSize;
                    uCorrection = 0u;
                    SetNoncontiguous();
                }


            } else {


                uFrontMisalign = reinterpret_cast<unsigned int>(GetMemoryFromChunk(pcMem)) & 15; // RULE-EXCEPTION: R4, dlmalloc alignment
                if (uFrontMisalign != 0u) {

                    pcAlignedMem = 16 - uFrontMisalign + pcAlignedMem;
                }



                if (pcSecondMem == NULL) {
                    pcSecondMem = static_cast<char *>(MoreMemory(0u));
                    m_xMallocState.m_uSystemAllocated = pcSecondMem - pcMem - uSize + m_xMallocState.m_uSystemAllocated;
                }
            }

            if (pcSecondMem != NULL) {
                m_xMallocState.m_pxTopChunk = reinterpret_cast<Asura_Memheap_Malloc_Chunk *>(pcAlignedMem); // RULE-EXCEPTION: R4, dlmalloc chunk pointer arithmetic
                SetHead(m_xMallocState.m_pxTopChunk, (pcSecondMem - pcAlignedMem + uCorrection) | 1);
                m_xMallocState.m_uSystemAllocated = m_xMallocState.m_uSystemAllocated + uCorrection;








                if (uOldTopSize != 0u) {




                    uOldTopSize = (uOldTopSize - 12) & 0xFFFFFFF0;
                    SetHead(pOldTopChunk, uOldTopSize | 1);





                    GetChunkAtOffset(pOldTopChunk, uOldTopSize)->m_uSize = 5u;
                    GetChunkAtOffset(pOldTopChunk, uOldTopSize + 4)->m_uSize = 5u;

                    if (uOldTopSize >= 16u) {

                        unsigned int uTemp = m_xMallocState.m_uTrimThresh;
                        m_xMallocState.m_uTrimThresh = 0xFFFFFFFF;
                        Free(GetMemoryFromChunk(pOldTopChunk));
                        m_xMallocState.m_uTrimThresh = uTemp;
                    }
                }
            }
        }


        uSum = m_xMallocState.m_uSystemAllocated;
        if (uSum > m_xMallocState.m_uMaxSystemAllocated) {

            m_xMallocState.m_uMaxSystemAllocated = uSum;
        }







        pxChunk = m_xMallocState.m_pxTopChunk;
        uSize = ChunkSize(pxChunk);


        if (uSize >= uBytes + 16) {

            uRemainderSize = uSize - uBytes;
            pxRemainderChunk = GetChunkAtOffset(pxChunk, uBytes);
            m_xMallocState.m_pxTopChunk = pxRemainderChunk;
            SetHead(pxChunk, uBytes | 1);
            SetHead(pxRemainderChunk, uRemainderSize | 1);



            return GetMemoryFromChunk(pxChunk);
        }
    }










    ASURA_ASSERT(false, "Cannot allocate more memory for memheap");
    return NULL;
}
// match: 0x00CCA5E0
// Asura_MemHeap::SystemTrim
bool Asura_MemHeap::SystemTrim(unsigned int uPad)
{
    unsigned int uTopSize;
    unsigned int uNumPagesToRelease;
    unsigned int uNumBytesToRelease;
    char *pcCurEndOfMem;
    char *pcNewEndOfMem;
    if (m_pfnTrimFunction == NULL) {
        return false;
    }
    uTopSize = ChunkSize(m_xMallocState.m_pxTopChunk);
    if (uTopSize < uPad + m_xMallocState.m_uPagesize * 2 + 16) {
        return false;
    }
    uNumPagesToRelease = ((uTopSize - uPad + m_xMallocState.m_uPagesize - 17) / m_xMallocState.m_uPagesize) - 1;
    uNumBytesToRelease = uNumPagesToRelease * m_xMallocState.m_uPagesize;
    pcCurEndOfMem = static_cast<char *>(MoreMemory(0u));
    if (pcCurEndOfMem == reinterpret_cast<char *>(m_xMallocState.m_pxTopChunk) + uTopSize) { // RULE-EXCEPTION: R4, dlmalloc chunk pointer arithmetic
        pcNewEndOfMem = static_cast<char *>(m_pfnTrimFunction(uNumBytesToRelease));

        if (pcNewEndOfMem != NULL) {













            ASURA_ASSERT(pcNewEndOfMem <= pcCurEndOfMem, "");

            m_xMallocState.m_pcEndOfMem = pcNewEndOfMem;
            unsigned int uNumBytesReleased = pcCurEndOfMem - pcNewEndOfMem;

            if (uNumBytesReleased > 0u) {
                m_xMallocState.m_uSystemAllocated = m_xMallocState.m_uSystemAllocated - uNumBytesReleased;
                SetHead(m_xMallocState.m_pxTopChunk, (uTopSize - uNumBytesReleased) | 1);
                return true;
            }
        }
    }


    return false;
}







// match: 0x00CCA7D0
// Asura_MemHeap::MoreMemory
void *Asura_MemHeap::MoreMemory(unsigned int uSize)
{
    char *pcAlloc;
    unsigned int uAllocSize;
    pcAlloc = NULL;
    uAllocSize = uSize;
    if (uSize == 0u) {
        return m_xMallocState.m_pcEndOfMem;
    }


    if (m_pcBaseMem == NULL && uSize != 0u && m_xMallocState.m_uMaxPages != 0u &&
        m_xMallocState.m_uSystemAllocated + uSize > m_xMallocState.m_uMaxPages * m_xMallocState.m_uPagesize) {

        ASURA_ASSERT(false, "Memheap allocation limit reached");
        return NULL;
    }

    if (m_pcBaseMem != NULL) {

        if (m_xMallinfo.m_uSystemMemCalls != 0u) {


            pcAlloc = NULL;

        } else {

            pcAlloc = m_pcBaseMem;
        }
    } else {
        if (m_pxParent != NULL) {
            pcAlloc = static_cast<char *>(m_pxParent->Alloc(uAllocSize));
        } else {
            if (m_pfnAllocFunction != NULL) {
                pcAlloc = static_cast<char *>(m_pfnAllocFunction(uAllocSize));
            } else {
                pcAlloc = static_cast<char *>(DefaultMemoryAllocator(uAllocSize));
            }
        }
    }
    if (pcAlloc != NULL) {
        m_xMallinfo.m_uSystemMemCalls = m_xMallinfo.m_uSystemMemCalls + 1;
        m_xMallocState.m_pcEndOfMem = pcAlloc + uSize;
        m_bUpdateMallinfo = true;
    }
    return pcAlloc;
} // pdbx: the closing brace's line entry is line 2290





// match: 0x00CCA9E0
// Asura_MemHeap::DefaultMemoryAllocator
void *Asura_MemHeap::DefaultMemoryAllocator(unsigned int uSize)
{
    void *pMem = Asura_Allocate(uSize, __FILE__, __LINE__, 0u);
    if (pMem != NULL) {
        m_xDefaultAllocs.AddToList(static_cast<char *>(pMem), true);
    }
    return pMem;
}
// pdbx: overlap: the first line entry of Asura_MemHeap::Wipe is line 2305, but line 2303 is the first free one
// match: 0x00CCAA80
// Asura_MemHeap::Wipe
void Asura_MemHeap::Wipe()
{
    ASURA_ASSERT(m_pcBaseMem, "Cannot wipe a dynamic memory heap");
    MutexAcquire();
    unsigned int uTrimThresh = m_xMallocState.m_uTrimThresh;
    unsigned int uTopPad = m_xMallocState.m_uTopPad;
    unsigned int uPagesize = m_xMallocState.m_uPagesize;
    unsigned int uMaxPages = m_xMallocState.m_uMaxPages;
    Asura_Memheap_Malloc_Chunk *pBinChunk;
    unsigned int u;
    Asura_Mem::Set(&m_xMallocState, 0, 868u);
    Asura_Mem::Set(&m_xMallinfo, 0, 40u);
    m_bUpdateMallinfo = true;
    m_xMallocState.m_uTrimThresh = uTrimThresh;
    m_xMallocState.m_uTopPad = uTopPad;
    m_xMallocState.m_uPagesize = uPagesize;
    m_xMallocState.m_uMaxPages = uMaxPages;




    u = 1u;
    for (; u < 96u; u = u + 1) {
        pBinChunk = GetBinAt(u);
        pBinChunk->m_pxNextChunk = pBinChunk;
        pBinChunk->m_pxPrevChunk = pBinChunk;
    }
    SetMaxFast(64u);

    m_xMallocState.m_pxTopChunk = GetUnsortedChunks();




    MutexRelease();
}


// match: 0x00CCAC60
// Asura_MemHeap::EnableThreadSafety
void Asura_MemHeap::EnableThreadSafety()
{
    m_bThreadSafetyEnabled = true;
}
// pdbx: overlap: the first line entry of Asura_MemHeap::DisableThreadSafety is line 2355, but line 2352 is the first free one
// match: 0x00CCACB0
// Asura_MemHeap::DisableThreadSafety
void Asura_MemHeap::DisableThreadSafety()
{
    m_bThreadSafetyEnabled = false;
} // pdbx: the closing brace's line entry is line 2357
// pdbx: overlap: the first line entry of Asura_MemHeap::DisableThreadSafetyWarning is line 2360, but line 2359 is the first free one
// match: 0x00CCAD00
// Asura_MemHeap::DisableThreadSafetyWarning
void Asura_MemHeap::DisableThreadSafetyWarning()
{
    m_bThreadSafetyWarningDisabled = true;
} // pdbx: the closing brace's line entry is line 2362
// pdbx: overlap: the first line entry of Asura_MemHeap::AcquireMutex is line 2366, but line 2366 is the first free one
// match: 0x00CCAD50
// Asura_MemHeap::AcquireMutex
void Asura_MemHeap::AcquireMutex()
{
    ASURA_ASSERT(m_bThreadSafetyEnabled, "Thread safety is not enabled on this memheap");
    MutexAcquire();
} // pdbx: the closing brace's line entry is line 2370
// pdbx: overlap: the first line entry of Asura_MemHeap::ReleaseMutex is line 2374, but line 2374 is the first free one
// match: 0x00CCAE10
// Asura_MemHeap::ReleaseMutex
void Asura_MemHeap::ReleaseMutex()
{
    ASURA_ASSERT(m_bThreadSafetyEnabled, "Thread safety is not enabled on this memheap");
    MutexRelease();
} // pdbx: the closing brace's line entry is line 2378

// pdbx: globals the PDB places in Asura_Memheap.obj (their lines are not recorded):
//   0x01A489A8  void *(__cdecl *Asura_List<char>::s_pMemSupplyFuncPtr)();
//   0x01A489B0  void (__cdecl *Asura_List<char>::s_pMemReturnFuncPtr)(void *);

// pdbx: functions the PDB places in Asura_Memheap.obj whose lines are in other files (or that have none):
//   0x00CCAED0  Asura_List<char>::Asura_List<char>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:73
//   0x00CCAF30  Asura_List<char>::~Asura_List<char>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:77
//   0x00CCAF80  Asura_List<char>::AddToList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:91
//   0x00CCB300  Asura_List<char>::RemoveFromListIfPresent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:229
//   0x00CCB0F0  Asura_List<char>::RemoveFromList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:247
//   0x00CCB1B0  Asura_List<char>::GetHeadObject  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:273
//   0x00CCB220  Asura_List<char>::ClearList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:350
//   0x00CCB390  Asura_List<char>::RemoveNodeFromList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:410
//   0x00CC6820  Asura_Memheap_Malloc_State::Asura_Memheap_Malloc_State  c:\sourcecode\asura_root\asura\independent\core\asura_memheap.h:110
//   0x00CC6880  Asura_MallocInfo::Asura_MallocInfo  c:\sourcecode\asura_root\asura\independent\core\asura_memheap.h:148
//   0x00CC68E0  Asura_Memheap_Core_Details::Asura_Memheap_Core_Details  c:\sourcecode\asura_root\asura\independent\core\asura_memheap.h:347
