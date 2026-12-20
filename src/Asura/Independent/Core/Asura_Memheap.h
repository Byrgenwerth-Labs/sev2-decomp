#pragma once

#include "Core/Asura_Multithread.h"
#include "Core/Memory/Asura_Mem.h"
#include "Collections/Deprecated/Asura_List.h"

class Asura_Memheap_Malloc_Chunk {
public:
    Asura_Memheap_Malloc_Chunk();
    unsigned int m_uPrevSize;
    unsigned int m_uSize;
    Asura_Memheap_Malloc_Chunk *m_pxNextChunk;
    Asura_Memheap_Malloc_Chunk *m_pxPrevChunk;
};

class Asura_Memheap_Malloc_State {
public:
    // match: 0x00CC6820
    Asura_Memheap_Malloc_State()
    {
        Asura_Mem::Set(this, 0, sizeof(Asura_Memheap_Malloc_State));
    }
    unsigned int m_uMaxFastSize;
    Asura_Memheap_Malloc_Chunk *m_apxFastbins[10];
    Asura_Memheap_Malloc_Chunk *m_pxTopChunk;
    Asura_Memheap_Malloc_Chunk *m_pxRemainderChunk;
    Asura_Memheap_Malloc_Chunk *m_apxMemoryBins[192];
    unsigned int m_uBinmap[4];
    unsigned int m_uTrimThresh;
    unsigned int m_uTopPad;
    unsigned int m_uPagesize;
    unsigned int m_uMaxPages;
    bool m_bContiguous;
    unsigned int m_uSystemAllocated;
    unsigned int m_uMaxSystemAllocated;
    char *m_pcEndOfMem;
};

class Asura_MallocInfo {
public:
    // match: 0x00CC6880
    Asura_MallocInfo()
    {
        Asura_Mem::Set(this, 0, sizeof(Asura_MallocInfo));
    }
    unsigned int m_uSystemAllocated;
    unsigned int m_uFreeChunks;
    unsigned int m_uFastbinBlocks;
    unsigned int m_uMaxSystemAllocated;
    unsigned int m_uSpaceInFreeFast;
    unsigned int m_uTotalAllocated;
    unsigned int m_uTotalFree;
    unsigned int m_uKeepCost;
    unsigned int m_uRequestedAllocations;
    unsigned int m_uSystemMemCalls;
};

class Asura_Memheap_Core_Details {
public:
    // match: 0x00CC68E0
    Asura_Memheap_Core_Details()
    {
        m_pfnAllocator = NULL;
        m_pfnTrimmer = NULL;
        m_bIsContiguous = true;
        m_uPageSize = 4096u;
        m_uMaxPages = 0u;
        m_uTrim = 0x40000;
        m_uPad = 0u;
    }
    Asura_Memheap_Core_Details(void *(__cdecl *)(unsigned int), void *(__cdecl *)(unsigned int), bool, unsigned int, unsigned int, unsigned int, unsigned int);
    void *(__cdecl *m_pfnAllocator)(unsigned int);
    void *(__cdecl *m_pfnTrimmer)(unsigned int);
    bool m_bIsContiguous;
    unsigned int m_uPageSize;
    unsigned int m_uMaxPages;
    unsigned int m_uTrim;
    unsigned int m_uPad;
};

class Asura_MemHeap {
public:
    Asura_MemHeap();
    Asura_MemHeap(void *, const unsigned int);
    Asura_MemHeap(const Asura_Memheap_Core_Details &);
    ~Asura_MemHeap();
    void *Alloc(unsigned int);
    void *Alloc(unsigned int, unsigned int);
    void Free(void *);
    void *Realloc(void *, unsigned int);
    unsigned int GetFreeAllocatedSpace() const;
    void PrintMallocInfo() const;
    Asura_MallocInfo GetMallocInfo() const;
    bool IsContiguous() const;
    void Wipe();
    void EnableThreadSafety();
    void DisableThreadSafety();
    void DisableThreadSafetyWarning();
    void AcquireMutex();
    void ReleaseMutex();
    bool Contains(const void *);
    bool Contains(const void *, const unsigned int);
private:
    void InitData();
    void SetCoreDetails(const Asura_Memheap_Core_Details *);
    void SetPageSize(unsigned int);
    void SetMaxPages(unsigned int);
    void SetTrimThreshold(unsigned int);
    void SetTopPad(unsigned int);
    void MallocInitState();
    void MallocConsolidate();
    void *SystemAlloc(unsigned int);
    bool SystemTrim(unsigned int);
    void UpdateMallinfo() const;
    unsigned int GetSizeFromRequest(unsigned int) const;
    void *MoreMemory(unsigned int);
    void SetFastchunks();
    bool HaveFastchunks() const;
    bool HaveAnyChunks() const;
    void SetAnyChunks();
    void ClearFastChunks();
    void SetInuseBitAtOffset(Asura_Memheap_Malloc_Chunk *, unsigned int);
    int GetInuseBitAtOffset(Asura_Memheap_Malloc_Chunk *, unsigned int) const;
    void SetMaxFast(unsigned int);
    bool InSmallbinRange(unsigned int) const;
    bool ChunkInUse(Asura_Memheap_Malloc_Chunk *) const;
    void UnlinkChunk(const Asura_Memheap_Malloc_Chunk *);
    void SetNoncontiguous();
    void SetContiguous();
    Asura_Memheap_Malloc_Chunk *NextChunk(Asura_Memheap_Malloc_Chunk *) const;
    Asura_Memheap_Malloc_Chunk *PrevChunk(Asura_Memheap_Malloc_Chunk *) const;
    Asura_Memheap_Malloc_Chunk *GetChunkFromMemory(void *) const;
    void *GetMemoryFromChunk(void *) const;
    unsigned int ChunkSize(const Asura_Memheap_Malloc_Chunk *) const;
    bool PrevChunkInUse(Asura_Memheap_Malloc_Chunk *) const;
    Asura_Memheap_Malloc_Chunk *GetChunkAtOffset(Asura_Memheap_Malloc_Chunk *, unsigned int) const;
    const Asura_Memheap_Malloc_Chunk *GetUnsortedChunks() const;
    Asura_Memheap_Malloc_Chunk *GetUnsortedChunks();
    unsigned int BlockFromIndex(unsigned int) const;
    unsigned int BitFromIndex(unsigned int) const;
    Asura_Memheap_Malloc_Chunk *GetNextBin(Asura_Memheap_Malloc_Chunk *) const;
    const Asura_Memheap_Malloc_Chunk *GetBinAt(unsigned int) const;
    Asura_Memheap_Malloc_Chunk *GetBinAt(unsigned int);
    unsigned int GetBinIndex(unsigned int) const;
    unsigned int GetBinmap(unsigned int) const;
    void MarkBin(unsigned int);
    unsigned int GetFastbinIndex(unsigned int) const;
    unsigned int GetLargebinIndex(unsigned int) const;
    unsigned int GetSmallbinIndex(unsigned int) const;
    void SetHeadSize(Asura_Memheap_Malloc_Chunk *, unsigned int);
    void SetHead(Asura_Memheap_Malloc_Chunk *, unsigned int);
    void SetFoot(Asura_Memheap_Malloc_Chunk *, unsigned int);
    bool IsAligned(void *) const;
    unsigned int GetMaxFastSize() const;
    void *DefaultMemoryAllocator(unsigned int);
    void MutexAcquire() const;
    void MutexRelease() const;

    char *m_pcBaseMem;
    unsigned int m_uBaseMemSize;
    Asura_MemHeap *m_pxParent;
    void *(__cdecl *m_pfnAllocFunction)(unsigned int);
    void *(__cdecl *m_pfnTrimFunction)(unsigned int);
    Asura_Memheap_Malloc_State m_xMallocState;
    mutable Asura_MallocInfo m_xMallinfo;
    Asura_List<char> m_xDefaultAllocs;
    bool m_bThreadSafetyEnabled;
    bool m_bThreadSafetyWarningDisabled;
    mutable Asura_Mutex m_xMutex;
    mutable bool m_bUpdateMallinfo;
    unsigned int m_uCreationThread;
};

static const unsigned int uASURA_MEMHEAP_MINSIZE = 16u;
