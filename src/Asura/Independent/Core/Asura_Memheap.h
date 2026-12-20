#pragma once

#include "Core/Asura_Multithread.h"
#include "Collections/Deprecated/Asura_List.h"

class Asura_Memheap_Malloc_Chunk;

class Asura_Memheap_Malloc_State {
public:
    Asura_Memheap_Malloc_State();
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
    Asura_MallocInfo();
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
    Asura_Memheap_Core_Details();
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
    char *m_pcBaseMem;
    unsigned int m_uBaseMemSize;
    Asura_MemHeap *m_pxParent;
    void *(__cdecl *m_pfnAllocFunction)(unsigned int);
    void *(__cdecl *m_pfnTrimFunction)(unsigned int);
    Asura_Memheap_Malloc_State m_xMallocState;
    Asura_MallocInfo m_xMallinfo;
    Asura_List<char> m_xDefaultAllocs;
    bool m_bThreadSafetyEnabled;
    bool m_bThreadSafetyWarningDisabled;
    Asura_Mutex m_xMutex;
    bool m_bUpdateMallinfo;
    unsigned int m_uCreationThread;
};
