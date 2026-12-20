#pragma once

#include "Core/Asura_Multithread.h"

class Asura_Mempool {
public:
    Asura_Mempool(unsigned int uElementSize, unsigned int uNumElements, unsigned char *pucPool = NULL);
    ~Asura_Mempool();
    bool DidAllocationSucceed() const;
    void *Allocate();
    void Deallocate(void *pMem);
    void Reset();
    unsigned int GetNumAllocated() const;
    // match: 0x013C5820
    unsigned int GetSizeOfElement() const { return m_uElementSize; }
    bool AllocatedThisMemory(const void *pMem) const;
private:
    unsigned char *GetElementAddress(const unsigned int uElement) const;
    bool IsFree(const unsigned int uElement) const;

    unsigned char *m_pucPool;
    unsigned char *m_pucNextFreeElement;
    bool m_bAllocatedOwnPool;
    unsigned int m_uElementSize;
    unsigned int m_uNumElements;
    unsigned int m_uNumAllocated;
    bool *m_pbAllocatedElement;
};

class Asura_ResizingMempool_Node;

class Asura_ResizingMempool {
public:
    Asura_ResizingMempool(unsigned int uNumElementsPerPool, unsigned int uElementSize, const char *szFile, const int iLine);
    ~Asura_ResizingMempool();
    void *Allocate();
    void Deallocate(void *pMem);
    void Reset();
    void ForceReset();
    bool IsEmpty() const;
    bool AllocatedThisMemory(const void *pMem) const;
    unsigned int GetSizeOfElement() const;
private:
    Asura_ResizingMempool &operator=(const Asura_ResizingMempool &);
    bool AddANewPool();
    Asura_ResizingMempool_Node *m_pxHeadOfPoolList;
    unsigned int m_uNumElementsPerPool;
    unsigned int m_uElementSize;
    const char *m_szFile;
    const int m_iLine;
    Asura_Mutex m_xAccess;
};
