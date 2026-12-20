#pragma once

#include "Core/Asura_Multithread.h"
#include "Core/Asura_Handle.h"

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

template <typename T> class Asura_TrackingHandlePool;
template <typename T> class Asura_TrackingHandlePool_Iterator;

template <typename T>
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

template <typename T>
class Asura_TrackingHandlePool_Iterator {
public:
    Asura_TrackingHandlePool_Iterator(const Asura_TrackingHandlePool_Iterator &);
    // match: 0x00B36D20
    Asura_TrackingHandlePool_Iterator(Asura_TrackingHandlePool<T> *pxObjectToIterate)
    {
        m_pxObjectToIterate = pxObjectToIterate;
        m_pxCurrentNode = m_pxObjectToIterate->m_pxHeadOfPoolList;
        m_iCurrentHandle = -1;
    }
    Asura_TrackingHandlePool_Iterator();
    // match: 0x00B365F0
    void Begin()
    {
        m_pxCurrentNode = NULL;
        m_pxCurrentPointer = NULL;
        if (m_pxObjectToIterate->m_pxHeadOfPoolList == NULL)
        {
            return;
        }
        m_pxCurrentNode = m_pxObjectToIterate->m_pxHeadOfPoolList;
        while (m_pxCurrentNode != NULL)
        {
            m_xHandleListIterator = m_pxCurrentNode->m_pxHandleList->GetIterator();
            m_xHandleListIterator.Begin();
            if (!m_xHandleListIterator.End())
            {
                m_iCurrentHandle = m_xHandleListIterator.GetCurrentHandle();
                m_pxCurrentPointer = &m_pxCurrentNode->m_pxElementPool[m_iCurrentHandle];
                return;
            }
            else
            {
                m_pxCurrentNode = m_pxCurrentNode->m_pxNextNode;
            }
        }
    }
    // match: 0x00B36950
    bool End() const
    {
        return (m_pxCurrentNode == NULL) || m_xHandleListIterator.End();
    }
    // match: 0x00B369E0
    void Next()
    {
        m_xHandleListIterator.Next();
        while (m_xHandleListIterator.End())
        {
            m_pxCurrentNode = m_pxCurrentNode->m_pxNextNode;
            if (m_pxCurrentNode == NULL)
            {
                return;
            }
            m_xHandleListIterator = m_pxCurrentNode->m_pxHandleList->GetIterator();
            m_xHandleListIterator.Begin();
        }
        m_iCurrentHandle = m_xHandleListIterator.GetCurrentHandle();
        m_pxCurrentPointer = &m_pxCurrentNode->m_pxElementPool[m_iCurrentHandle];
    }
    int GetCurrentHandle() const;
    // match: 0x00B36B30
    T *GetCurrentPointer() const { return m_pxCurrentPointer; }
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

template <typename T>
class Asura_TrackingHandlePool {
    friend class Asura_TrackingHandlePool_Iterator<T>;
    typedef Asura_TrackingHandlePool_Iterator<T> Iterator;
public:
    Asura_TrackingHandlePool(unsigned int, int);
    ~Asura_TrackingHandlePool();
    // match: 0x00B36590
    Asura_TrackingHandlePool_Iterator<T> GetIterator() { return Asura_TrackingHandlePool_Iterator<T>(this); }
    void Reset();
    int Allocate();
    void Deallocate(const int);
    T *GetPointer(const int);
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
