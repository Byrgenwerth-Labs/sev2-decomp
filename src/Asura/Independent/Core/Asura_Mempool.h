#pragma once

#include "Core/Asura_Multithread.h"

class Asura_Mempool {
public:
    Asura_Mempool(unsigned int uElementSize, unsigned int uNumElements, unsigned char *pucPool = NULL);
    ~Asura_Mempool();
    bool DidAllocationSucceed() const;

























































    // match: 0x00D62660
    void *Allocate()
    {
        if (!m_pucNextFreeElement) {

            return NULL;
        }


        if (m_pbAllocatedElement) {

            m_pbAllocatedElement[(m_pucNextFreeElement - m_pucPool) / m_uElementSize] = true;
        }

        ++m_uNumAllocated;

        void *pMem = m_pucNextFreeElement;
        Asura_Mem::Copy(&m_pucNextFreeElement, pMem, sizeof(m_pucNextFreeElement));
        return pMem;
    }
    // match: 0x00D62780
    void Deallocate(void *pMem)
    {
        // guess: the allocation checks share a scope (ucIgnore publics in scopes 4, 14 and 27).
        {
            ASURA_ASSERT(m_pucPool <= pMem, "Pointer is off the front of the Mempool");
            ASURA_ASSERT(pMem < (m_pucPool + (m_uElementSize * m_uNumElements)), "Pointer is off the end of the Mempool");
            if (m_pbAllocatedElement) {

                unsigned int uElementIndex = (static_cast<unsigned char *>(pMem) - m_pucPool) / m_uElementSize;



                ASURA_ASSERT(m_pbAllocatedElement[uElementIndex], "Deallocate called on element not allocated");

                m_pbAllocatedElement[uElementIndex] = false;
            }
        }


        --m_uNumAllocated;

        Asura_Mem::Copy(pMem, &m_pucNextFreeElement, sizeof(m_pucNextFreeElement));
        m_pucNextFreeElement = static_cast<unsigned char *>(pMem);
    }

    void Reset();



























    // match: 0x00D62E00
    unsigned int GetNumAllocated() const { return m_uNumAllocated; }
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

class Asura_ResizingMempool_Node {
    friend class Asura_ResizingMempool;
    static Asura_ResizingMempool_Node *Create(unsigned int, unsigned int, const char *, int);
    Asura_ResizingMempool_Node();
    ~Asura_ResizingMempool_Node();
    void *Allocate();
    void Deallocate(void *);
    void Reset(unsigned int, unsigned int);
    unsigned char *m_pucMemoryPool;
    unsigned char *m_pucNextFreeElement;
    unsigned int m_uNumAllocatedBlocks;
    Asura_ResizingMempool_Node *m_pxNextNode;
};

class Asura_ResizingMempool {
public:
    Asura_ResizingMempool(unsigned int uNumElementsPerPool, unsigned int uElementSize, const char *szFile, const int iLine);
    ~Asura_ResizingMempool();
    void *Allocate();
    void Deallocate(void *pMem);
    void Reset();
    // match: 0x010EC450
    void ForceReset()
    {
        if (m_pxHeadOfPoolList != NULL)
        {
            delete m_pxHeadOfPoolList;
            m_pxHeadOfPoolList = NULL;
        }
    }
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

#include "Core/Asura_Handle.h"

template<class T> class Asura_TrackingHandlePool_Node;
template<class T> class Asura_TrackingHandlePool_Iterator;

template<class T>
class Asura_TrackingHandlePool {
    friend class Asura_TrackingHandlePool_Iterator<T>;
public:
    typedef Asura_TrackingHandlePool_Iterator<T> Iterator;

    Asura_TrackingHandlePool(unsigned int, int);
    ~Asura_TrackingHandlePool();
    Iterator GetIterator();
    void Reset();
    int Allocate();
    void Deallocate(const int);
    T *GetPointer(const int iHandle);
    void Traverse(void (__cdecl *)(T *, void *), void *);
    void Traverse(void (__cdecl *)(T *));
    bool ContainsHandle(int);
private:
    bool AddANewPool();
    Asura_TrackingHandlePool_Node<T> *FindNodeWithHandle(const int) const;
    Asura_TrackingHandlePool_Node<T> *m_pxHeadOfPoolList;
    unsigned int m_uNumberOfElementsPerPool;
    int m_iStartHandle;
};

template<class T>
class Asura_TrackingHandlePool_Node {
public:
    static Asura_TrackingHandlePool_Node *Create(unsigned int, int);
    Asura_TrackingHandlePool_Node();
    ~Asura_TrackingHandlePool_Node();
    int Allocate();
    void Deallocate(int);
    T *GetPointer(int);
    void Traverse(void (__cdecl *)(T *, void *), void *);
    void Traverse(void (__cdecl *)(T *));

    T *m_pxElementPool;
    Asura_Tracking_Handle_List *m_pxHandleList;
    int m_iLowestHandle;
    Asura_TrackingHandlePool_Node *m_pxNextNode;
};

template<class T>
class Asura_TrackingHandlePool_Iterator {
public:
    Asura_TrackingHandlePool_Iterator(const Asura_TrackingHandlePool_Iterator &);
    Asura_TrackingHandlePool_Iterator(Asura_TrackingHandlePool<T> *);
    Asura_TrackingHandlePool_Iterator();
    void Begin();
    bool End() const;
    void Next();
    int GetCurrentHandle() const;
    T *GetCurrentPointer() const;
    bool Done() const;
    T *GetCurrent() const;
    void Restart();
private:
    Asura_TrackingHandlePool<T> *m_pxObjectToIterate;
    Asura_TrackingHandlePool_Node<T> *m_pxCurrentNode;
    Asura_Tracking_Handle_List_Iterator m_xHandleListIterator;
    int m_iCurrentHandle;
    T *m_pxCurrentPointer;
};
