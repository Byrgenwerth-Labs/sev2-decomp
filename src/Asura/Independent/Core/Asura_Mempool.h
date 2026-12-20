#pragma once

#include "Core/Asura_Multithread.h"
#include "Core/Asura_Handle.h"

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

template<class T> class Asura_TrackingHandlePool_Node;
template<class T> class Asura_TrackingHandlePool_Iterator;
template<class T> class Asura_TrackingHandlePool;

template<class T>
class Asura_TrackingHandlePool_Node {
public:
    static Asura_TrackingHandlePool_Node<T> *Create(unsigned int uNumberOfElementsPerPool, int iStartHandle);
    Asura_TrackingHandlePool_Node();
    ~Asura_TrackingHandlePool_Node();
    int Allocate();
    void Deallocate(int iHandle);
    T *GetPointer(int iHandle);
    void Traverse(void (__cdecl *pfnCallback)(T *, void *), void *pData);
    void Traverse(void (__cdecl *pfnCallback)(T *));

    T *m_pxElementPool;
    Asura_Tracking_Handle_List *m_pxHandleList;
    int m_iLowestHandle;
    Asura_TrackingHandlePool_Node<T> *m_pxNextNode;
};

template<class T>
class Asura_TrackingHandlePool_Iterator {
public:
    Asura_TrackingHandlePool_Iterator(const Asura_TrackingHandlePool_Iterator<T> &xOther);
    Asura_TrackingHandlePool_Iterator(Asura_TrackingHandlePool<T> *pxObjectToIterate);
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

template<class T>
class Asura_TrackingHandlePool {
    friend class Asura_TrackingHandlePool_Iterator<T>;
public:
    typedef Asura_TrackingHandlePool_Iterator<T> Iterator;

    Asura_TrackingHandlePool(unsigned int uNumberOfElementsPerPool, int iStartHandle);
    ~Asura_TrackingHandlePool();
    Iterator GetIterator();
    void Reset();
    int Allocate();
    void Deallocate(const int iHandle);
    T *GetPointer(const int iHandle);
    void Traverse(void (__cdecl *pfnCallback)(T *, void *), void *pData);
    void Traverse(void (__cdecl *pfnCallback)(T *));
    bool ContainsHandle(int iHandle);
private:
    bool AddANewPool();
    Asura_TrackingHandlePool_Node<T> *FindNodeWithHandle(const int iHandle) const;
    Asura_TrackingHandlePool_Node<T> *m_pxHeadOfPoolList;
    unsigned int m_uNumberOfElementsPerPool;
    int m_iStartHandle;
};
















































































































































































































































































































































































































































// match: 0x011E0690
template<class T>
inline Asura_TrackingHandlePool_Node<T> *Asura_TrackingHandlePool_Node<T>::Create(unsigned int uNumberOfElementsPerPool, int iStartHandle)
{
    Asura_TrackingHandlePool_Node<T> *pxNode = new Asura_TrackingHandlePool_Node<T>;

    if (!pxNode) {

        return NULL;
    }

    pxNode->m_pxElementPool = new T[uNumberOfElementsPerPool];
    pxNode->m_pxHandleList = new Asura_Tracking_Handle_List(uNumberOfElementsPerPool);

    if (!pxNode->m_pxElementPool || !pxNode->m_pxHandleList) {

        delete pxNode;

        return NULL;
    }

    pxNode->m_iLowestHandle = iStartHandle;

    return pxNode;
}
// match: 0x011E0970
template<class T> inline Asura_TrackingHandlePool_Node<T>::Asura_TrackingHandlePool_Node() {
    m_pxElementPool = NULL;
    m_pxHandleList = NULL;
    m_pxNextNode = NULL;
}
// match: 0x011E0320
template<class T> inline Asura_TrackingHandlePool_Node<T>::~Asura_TrackingHandlePool_Node() {
    delete[] m_pxElementPool;
    delete m_pxHandleList;
    delete m_pxNextNode;
}
// match: 0x011E0440
template<class T> inline int Asura_TrackingHandlePool_Node<T>::Allocate() {
    int iHandle = ASURA_INVALID_HANDLE;
    if (m_pxHandleList->GetNewHandle(iHandle)) {
        iHandle += m_iLowestHandle;
    }
    return iHandle;
}
// match: 0x011E0500
template<class T> inline void Asura_TrackingHandlePool_Node<T>::Deallocate(int iHandle) {
    m_pxHandleList->ReleaseHandle(iHandle - m_iLowestHandle);
}







// match: 0x011E0580
template<class T> inline T *Asura_TrackingHandlePool_Node<T>::GetPointer(int iHandle)
{
    iHandle -= m_iLowestHandle;
    ASURA_ASSERT(m_pxHandleList->IsValidHandle(iHandle), "Bad handle in tracking handle pool!");

    return m_pxHandleList->IsActiveHandle(iHandle) ? &m_pxElementPool[iHandle] : NULL;
}

// match: 0x011E00D0
template<class T>
inline Asura_TrackingHandlePool_Iterator<T>::Asura_TrackingHandlePool_Iterator(Asura_TrackingHandlePool<T> *pxObjectToIterate)
{
    m_pxObjectToIterate = pxObjectToIterate;
    m_pxCurrentNode = m_pxObjectToIterate->m_pxHeadOfPoolList;
    m_iCurrentHandle = ASURA_INVALID_HANDLE;
}

// match: 0x011E21B0
template<class T>
inline void Asura_TrackingHandlePool_Iterator<T>::Begin()
{
    m_pxCurrentNode = NULL;
    m_pxCurrentPointer = NULL;
    if (m_pxObjectToIterate->m_pxHeadOfPoolList == NULL) {
        return;
    }
    m_pxCurrentNode = m_pxObjectToIterate->m_pxHeadOfPoolList;
    while (m_pxCurrentNode != NULL) {
        m_xHandleListIterator = m_pxCurrentNode->m_pxHandleList->GetIterator();
        m_xHandleListIterator.Begin();
        if (!m_xHandleListIterator.End()) {
            m_iCurrentHandle = m_xHandleListIterator.GetCurrentHandle();
            m_pxCurrentPointer = &m_pxCurrentNode->m_pxElementPool[m_iCurrentHandle];
            return;
        } else {
            m_pxCurrentNode = m_pxCurrentNode->m_pxNextNode;
        }
    }
}

// match: 0x011E1EE0
template<class T>
inline bool Asura_TrackingHandlePool_Iterator<T>::End() const
{
    return (m_pxCurrentNode == NULL) || m_xHandleListIterator.End();
}

// match: 0x011E1D40
template<class T>
inline void Asura_TrackingHandlePool_Iterator<T>::Next()
{
    m_xHandleListIterator.Next();
    while (m_xHandleListIterator.End()) {
        m_pxCurrentNode = m_pxCurrentNode->m_pxNextNode;
        if (m_pxCurrentNode == NULL) {
            return;
        }
        m_xHandleListIterator = m_pxCurrentNode->m_pxHandleList->GetIterator();
        m_xHandleListIterator.Begin();
    }
    m_iCurrentHandle = m_xHandleListIterator.GetCurrentHandle();
    m_pxCurrentPointer = &m_pxCurrentNode->m_pxElementPool[m_iCurrentHandle];
}

// match: 0x011E1F70
template<class T>
inline T *Asura_TrackingHandlePool_Iterator<T>::GetCurrentPointer() const
{
    return m_pxCurrentPointer;
}

// match: 0x011E1E40
template<class T>
inline bool Asura_TrackingHandlePool_Iterator<T>::Done() const
{
    return End();
}

// match: 0x011E1E90
template<class T>
inline T *Asura_TrackingHandlePool_Iterator<T>::GetCurrent() const
{
    return GetCurrentPointer();
}

// match: 0x011E2160
template<class T>
inline void Asura_TrackingHandlePool_Iterator<T>::Restart()
{
    Begin();
}

// match: 0x011DFB20
template<class T>
inline Asura_TrackingHandlePool<T>::Asura_TrackingHandlePool(unsigned int uNumberOfElementsPerPool, int iStartHandle)
{
    m_pxHeadOfPoolList = NULL;
    m_uNumberOfElementsPerPool = uNumberOfElementsPerPool;
    m_iStartHandle = iStartHandle;
}

// match: 0x011DFB80
template<class T>
inline Asura_TrackingHandlePool<T>::~Asura_TrackingHandlePool()
{
    delete m_pxHeadOfPoolList;
}

// match: 0x011DFC20
template<class T>
inline Asura_TrackingHandlePool_Iterator<T> Asura_TrackingHandlePool<T>::GetIterator()
{
    return Asura_TrackingHandlePool_Iterator<T>(this);
}

// match: 0x011DFC80
template<class T>
inline void Asura_TrackingHandlePool<T>::Reset()
{
    delete m_pxHeadOfPoolList;
    m_pxHeadOfPoolList = NULL;
}

// match: 0x011DFD20
template<class T>
inline int Asura_TrackingHandlePool<T>::Allocate()
{
    Asura_TrackingHandlePool_Node<T> *pxNode = m_pxHeadOfPoolList;
    while (pxNode != NULL) {
        const int iHandle = pxNode->Allocate();
        if (iHandle != ASURA_INVALID_HANDLE) {
            return iHandle;
        }
        pxNode = pxNode->m_pxNextNode;
    }
    if (AddANewPool()) {
        return m_pxHeadOfPoolList->Allocate();
    } else {
        return ASURA_INVALID_HANDLE;
    }
}


























































// match: 0x011DFDD0
template<class T>
inline void Asura_TrackingHandlePool<T>::Deallocate(const int iHandle)
{
    if (iHandle == ASURA_INVALID_HANDLE) {

        ASURA_ASSERT(false, "Invalid handle");
        return;
    }



    Asura_TrackingHandlePool_Node<T> *pxNode = FindNodeWithHandle(iHandle);
    if (pxNode != NULL) {

        pxNode->Deallocate(iHandle);
    } else {

        ASURA_ASSERT(false, "Handle does not correspond to any in list");
    }
}
// match: 0x011DFF10
template<class T>
inline T *Asura_TrackingHandlePool<T>::GetPointer(const int iHandle)
{
    if (iHandle == ASURA_INVALID_HANDLE) {
        ASURA_ASSERT(false, "Invalid handle");
        return NULL;
    }

    Asura_TrackingHandlePool_Node<T> *pxNode = FindNodeWithHandle(iHandle);
    if (pxNode != NULL) {
        T *pxElement = pxNode->GetPointer(iHandle);
        if (pxElement != NULL) {
            return pxElement;
        }
    } else {




        ASURA_ASSERT(false, "Handle does not correspond to any in list");
    }
    return NULL;
}












































// match: 0x011E0150
template<class T>
inline bool Asura_TrackingHandlePool<T>::AddANewPool()
{
    int iLowestHandle = m_iStartHandle;
    Asura_TrackingHandlePool_Node<T> *pxNode = m_pxHeadOfPoolList;
    while (pxNode != NULL) {
        if (pxNode->m_iLowestHandle == iLowestHandle) {
            iLowestHandle += m_uNumberOfElementsPerPool;
            pxNode = m_pxHeadOfPoolList;
        } else {
            pxNode = pxNode->m_pxNextNode;
        }
    }

    pxNode = Asura_TrackingHandlePool_Node<T>::Create(m_uNumberOfElementsPerPool, iLowestHandle);
    if (pxNode == NULL) {
        ASURA_ASSERT(false, "Out of memory!");
        return false;
    }

    pxNode->m_pxNextNode = m_pxHeadOfPoolList;
    m_pxHeadOfPoolList = pxNode;
    return true;
}

// match: 0x011E0290
template<class T>
inline Asura_TrackingHandlePool_Node<T> *Asura_TrackingHandlePool<T>::FindNodeWithHandle(const int iHandle) const
{
    Asura_TrackingHandlePool_Node<T> *pxNode = m_pxHeadOfPoolList;
    while (pxNode != NULL) {
        if (pxNode->m_iLowestHandle <= iHandle && iHandle < (int)(pxNode->m_iLowestHandle + m_uNumberOfElementsPerPool)) {
            return pxNode;
        }
        pxNode = pxNode->m_pxNextNode;
    }
    return NULL;
}
