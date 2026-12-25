#pragma once

#include "Core/Asura_Multithread.h"

class Asura_Mempool {
public:






















    // match: 0x00CB4610
    Asura_Mempool(unsigned int uElementSize, unsigned int uNumElements, unsigned char *pucPool = NULL) {

        ASURA_ASSERT(uElementSize > 0, "Invalid element size.");
        ASURA_ASSERT(uNumElements > 0, "Invalid element count.");





        ASURA_ASSERT(uElementSize >= sizeof(u_char*), "Elements are too small.");

        m_bAllocatedOwnPool = pucPool == NULL;
        m_pucPool = pucPool ? pucPool : new unsigned char[uElementSize * uNumElements];


        m_pbAllocatedElement = m_bAllocatedOwnPool ? new bool[uNumElements] : NULL;


        m_uElementSize = uElementSize;
        m_uNumElements = uNumElements;

        Reset();
    }
    // match: 0x00CB4B80
    // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
    ~Asura_Mempool() {

        delete[] m_pbAllocatedElement;


        if (m_bAllocatedOwnPool) {

            delete[] m_pucPool;
        }
    }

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
    // match: 0x00CB4840
    void Reset() {
        m_pucNextFreeElement = m_pucPool;
        if (!m_pucNextFreeElement) { return; }

        for (unsigned int u = 0; u < m_uNumElements - 1; u++) {

            unsigned char *pucNode = m_pucPool + u * m_uElementSize;
            unsigned char *pucNextNode = m_pucPool + (u + 1) * m_uElementSize;

            Asura_Mem::Copy(pucNode, &pucNextNode, sizeof(pucNextNode));
        }

        unsigned char *pucNULL = NULL;
        Asura_Mem::Copy(m_pucPool + (m_uNumElements - 1) * m_uElementSize, &pucNULL, sizeof(pucNULL));


        if (m_pbAllocatedElement != NULL) {

            for (unsigned int u = 0; u < m_uNumElements; u++) {

                m_pbAllocatedElement[u] = false;
            }
        }


        m_uNumAllocated = 0;
    }

    // match: 0x00D62E00
    unsigned int GetNumAllocated() const { return m_uNumAllocated; }
    // match: 0x013C5820
    unsigned int GetSizeOfElement() const { return m_uElementSize; }
    bool AllocatedThisMemory(const void *pMem) const;
private:
    friend class Asura_Mempool_ConstIterator;





    // match: 0x01072A00
    unsigned char *GetElementAddress(const unsigned int uElement) const
    {
        return m_pucPool + (uElement * m_uElementSize);
    }
    // match: 0x01072920
    bool IsFree(const unsigned int uElement) const
    {
        unsigned char *const pucElementAddr = GetElementAddress(uElement);

        unsigned char *pucNextFreeElement = m_pucNextFreeElement;
        while (pucNextFreeElement != NULL)
        {
            if (pucElementAddr == pucNextFreeElement)
            {
                return true;
            }

            Asura_Mem::Copy(&pucNextFreeElement, pucNextFreeElement, sizeof(pucNextFreeElement));
        }

        return false;
    }

    unsigned char *m_pucPool;
    unsigned char *m_pucNextFreeElement;
    bool m_bAllocatedOwnPool;
    unsigned int m_uElementSize;
    unsigned int m_uNumElements;
    unsigned int m_uNumAllocated;
    bool *m_pbAllocatedElement;
};







class Asura_Mempool_ConstIterator {
public:





    // match: 0x01072830
    Asura_Mempool_ConstIterator(const Asura_Mempool &xMempool) : m_xMempool(xMempool) {
        Begin();
    }
    // match: 0x01072890
    void Begin()
    {
        m_uCurrentElement = 0;

        if (m_xMempool.m_uNumElements && m_xMempool.IsFree(m_uCurrentElement))
        {
            Next();
        }
    }
    // match: 0x01072A50
    bool Done() const
    {
        return m_uCurrentElement == m_xMempool.m_uNumElements;
    }
    // match: 0x01072AA0
    const unsigned char *GetCurrent() const
    {
        if (m_uCurrentElement < m_xMempool.m_uNumElements)
        {
            return m_xMempool.GetElementAddress(m_uCurrentElement);

        } else {

            return NULL;
        }
    }
    // match: 0x01072B20
    void Next()
    {
        while (++m_uCurrentElement < m_xMempool.m_uNumElements && m_xMempool.IsFree(m_uCurrentElement))
        {
        }
    }
private:
    const Asura_Mempool &m_xMempool;
    unsigned int m_uCurrentElement;
};

#include "Core/Asura_Handle.h"
template<class T> class Asura_TrackingHandlePool;

class Asura_ResizingMempool_Node {
    friend class Asura_ResizingMempool;
    static Asura_ResizingMempool_Node *Create(unsigned int, unsigned int, const char *, int);
    friend class Asura_ResizingMempool_ConstIterator;






    // match: 0x00B47800
    Asura_ResizingMempool_Node()
    {
        m_uNumAllocatedBlocks = 0;
        m_pucMemoryPool = NULL;
        m_pxNextNode = NULL;
        m_pucNextFreeElement = NULL;
    }
    // match: 0x00B41DB0
    ~Asura_ResizingMempool_Node()
    {
        delete[] m_pucMemoryPool;
        delete m_pxNextNode;
    }
    // match: 0x00B47500
    void *Allocate()
    {
        if (!m_pucNextFreeElement)
        {
            return NULL;
        }

        void *pMem = m_pucNextFreeElement;
        Asura_Mem::Copy(&m_pucNextFreeElement, pMem, sizeof(m_pucNextFreeElement));

        m_uNumAllocatedBlocks++;

        return pMem;
    }
    // match: 0x00B47D20
    void Deallocate(void *pMem)
    {
        Asura_Mem::Copy(pMem, &m_pucNextFreeElement, sizeof(m_pucNextFreeElement));
        m_pucNextFreeElement = static_cast<unsigned char *>(pMem);

        m_uNumAllocatedBlocks--;
    }
    // match: 0x00B47870
    void Reset(unsigned int uNumElementsPerPool, unsigned int uElementSize)
    {
        m_pucNextFreeElement = m_pucMemoryPool;

        for (unsigned int u = 0; u < uNumElementsPerPool - 1; u++)
        {
            void *pNode = m_pucMemoryPool + u * uElementSize;
            unsigned char *pucNextNode = m_pucMemoryPool + (u + 1) * uElementSize;

            Asura_Mem::Copy(pNode, &pucNextNode, sizeof(pucNextNode));
        }

        unsigned char *pucNULL = NULL;
        Asura_Mem::Copy(m_pucMemoryPool + (uNumElementsPerPool - 1) * uElementSize, &pucNULL, sizeof(pucNULL));
    }
    unsigned char *m_pucMemoryPool;
    unsigned char *m_pucNextFreeElement;
    unsigned int m_uNumAllocatedBlocks;
    Asura_ResizingMempool_Node *m_pxNextNode;
};
#include "Core/Asura_MemoryManagement_DebugOff.h"







// match: 0x00B476A0
inline Asura_ResizingMempool_Node *Asura_ResizingMempool_Node::Create(unsigned int uNumElementsPerPool, unsigned int uElementSize, const char *szFile, int iLine)
{


    Asura_ResizingMempool_Node *pxNode = new (szFile, iLine, 0) Asura_ResizingMempool_Node;




    if (!pxNode)
    {
        return NULL;
    }



    pxNode->m_pucMemoryPool = new (szFile, iLine, 0) unsigned char[uNumElementsPerPool * uElementSize];




    if (!pxNode->m_pucMemoryPool)
    {
        delete pxNode;

        return NULL;
    }

    pxNode->Reset(uNumElementsPerPool, uElementSize);

    return pxNode;
}
#include "Core/Asura_MemoryManagement_DebugOn.h"



class Asura_ResizingMempool {
public:
    friend class Asura_ResizingMempool_ConstIterator;




    // match: 0x00B418F0
    Asura_ResizingMempool(unsigned int uNumElementsPerPool, unsigned int uElementSize, const char *szFile, const int iLine)
        :
        m_szFile(szFile ? szFile : __FILE__),
        m_iLine(iLine ? iLine : __LINE__)

    {

        ASURA_ASSERT(uElementSize >= sizeof(u_char*), "Elements are too small.");


        ASURA_ASSERT(szFile, "debug info for mempool missing - add __FILE__ and __LINE__ to constructor params");

        m_pxHeadOfPoolList = NULL;

        m_uNumElementsPerPool = uNumElementsPerPool;
        m_uElementSize = uElementSize;
    }
    // match: 0x00B42100
    ~Asura_ResizingMempool()
    {
        delete m_pxHeadOfPoolList;
    }
    // match: 0x00B471D0
    void *Allocate()
    {
        m_xAccess.Lock();















        Asura_ResizingMempool_Node *pxNode = m_pxHeadOfPoolList;


        while (pxNode)
        {
            void *pMem = pxNode->Allocate();


            if (pMem)
            {
                m_xAccess.Unlock();
                return pMem;
            }


            pxNode = pxNode->m_pxNextNode;
        }


        if (AddANewPool())
        {
            void *pMem = m_pxHeadOfPoolList->Allocate();
            m_xAccess.Unlock();
            return pMem;
        }
        else
        {
            m_xAccess.Unlock();
            return NULL;
        }
    }
    // match: 0x00B47AE0
    void Deallocate(void *pMem)
    {
        m_xAccess.Lock();

        Asura_ResizingMempool_Node *pxNode = m_pxHeadOfPoolList;
        Asura_ResizingMempool_Node **ppxPrevious = &m_pxHeadOfPoolList;

        unsigned int uPoolSize = m_uElementSize * m_uNumElementsPerPool;

        while (pxNode)
        {
            if (pMem >= pxNode->m_pucMemoryPool && pMem < pxNode->m_pucMemoryPool + uPoolSize)
            {

                {
                    unsigned int uOffset = static_cast<unsigned char *>(pMem) - pxNode->m_pucMemoryPool;
                    ASURA_ASSERT((uOffset / m_uElementSize) * m_uElementSize == uOffset, "Pointer not on element boundary!");
                }


                pxNode->Deallocate(pMem);

                if (pxNode->m_uNumAllocatedBlocks == 0)
                {
                    *ppxPrevious = pxNode->m_pxNextNode;

                    pxNode->m_pxNextNode = NULL;

                    delete pxNode;
                }
                m_xAccess.Unlock();
                return;
            }

            ppxPrevious = &pxNode->m_pxNextNode;
            pxNode = pxNode->m_pxNextNode;
        }
        m_xAccess.Unlock();

        ASURA_ASSERT(false, "Element not found in memory pool!");

    }
    // match: 0x00B41C00
    void Reset()
    {
        if (!m_pxHeadOfPoolList) return;



        ASURA_ASSERTF(!m_pxHeadOfPoolList->m_uNumAllocatedBlocks, "Resetting a non-empty pool! Must clear up allocations before reset! NumberOfAllocatedBlocks: %u", m_pxHeadOfPoolList->m_uNumAllocatedBlocks);
        if (m_pxHeadOfPoolList->m_uNumAllocatedBlocks) return;

        delete m_pxHeadOfPoolList;
        m_pxHeadOfPoolList = NULL;
    }






    // match: 0x010EC450
    void ForceReset()
    {
        if (m_pxHeadOfPoolList != NULL)
        {
            delete m_pxHeadOfPoolList;
            m_pxHeadOfPoolList = NULL;
        }
    }

    // match: 0x00B59E10
    bool IsEmpty() const
    {
        return m_pxHeadOfPoolList == NULL;
    }

    // match: 0x00B68740
    bool AllocatedThisMemory(const void *pMem) const
    {
        const unsigned int uPoolSize = m_uElementSize * m_uNumElementsPerPool;

        Asura_ResizingMempool_Node *pxNode = m_pxHeadOfPoolList;
        while (pxNode != NULL)
        {
            if (pxNode->m_pucMemoryPool <= pMem && pMem < pxNode->m_pucMemoryPool + uPoolSize)
            {
                unsigned int uElementIndex = static_cast<unsigned int>(static_cast<const unsigned char *>(pMem) - pxNode->m_pucMemoryPool) / m_uElementSize;
                return uElementIndex < m_uNumElementsPerPool;
            }

            pxNode = pxNode->m_pxNextNode;
        }

        return false;
    }
    // match: 0x00CD5700
    unsigned int GetSizeOfElement() const { return m_uElementSize; }
private:



    // match: 0x00B475A0
    bool AddANewPool()
    {
        Asura_ResizingMempool_Node *pxNode = Asura_ResizingMempool_Node::Create(m_uNumElementsPerPool, m_uElementSize, m_szFile, m_iLine);




        if (!pxNode)
        {


            ASURA_ASSERT(false, "Out of memory!");

            return false;
        }


        pxNode->m_pxNextNode = m_pxHeadOfPoolList;
        m_pxHeadOfPoolList = pxNode;

        return true;
    }
    Asura_ResizingMempool_Node *m_pxHeadOfPoolList;
    unsigned int m_uNumElementsPerPool;
    unsigned int m_uElementSize;
    const char *m_szFile;
    const int m_iLine;
    Asura_Mutex m_xAccess;
};
















class Asura_ResizingMempool_ConstIterator {
public:

    // match: 0x0143D720
    Asura_ResizingMempool_ConstIterator(const Asura_ResizingMempool &xMemPool)
        : m_xMemPool(xMemPool), m_pxCurrentNode(xMemPool.m_pxHeadOfPoolList), m_uCurrentNodeIndex(0), m_pucCurrentElement(NULL), m_uCurrentElementIndexInPool(0), m_pucUsedNodeBitList(NULL)
    {
        if (xMemPool.m_pxHeadOfPoolList != NULL && xMemPool.m_pxHeadOfPoolList->m_uNumAllocatedBlocks > 0) {

            unsigned int uNumNodes = 0;
            while (m_pxCurrentNode != NULL) {

                m_pxCurrentNode = m_pxCurrentNode->m_pxNextNode;
                uNumNodes++;
            }
            m_pxCurrentNode = xMemPool.m_pxHeadOfPoolList;

            const unsigned int uNumChars = (uNumNodes * xMemPool.m_uNumElementsPerPool + 7) / 8;
            m_pucUsedNodeBitList = new unsigned char[uNumChars];
            Asura_Mem::Set(m_pucUsedNodeBitList, 0xFF, uNumChars);

            unsigned int uNodeItr = 0;
            const unsigned char *pucNextFreeElement = m_pxCurrentNode->m_pucNextFreeElement;
            while (m_pxCurrentNode != NULL) {

                while (pucNextFreeElement != NULL) {

                    unsigned int uElementIndexInPool = (pucNextFreeElement - m_pxCurrentNode->m_pucMemoryPool) / m_xMemPool.m_uElementSize;
                    unsigned int uAbsoluteElementIndex = uNodeItr * m_xMemPool.m_uNumElementsPerPool + uElementIndexInPool;
                    unsigned int uCharIndex = uAbsoluteElementIndex / 8;
                    unsigned int uBitIndex = uAbsoluteElementIndex - uCharIndex * 8;

                    m_pucUsedNodeBitList[uCharIndex] &= ~(1 << uBitIndex);

                    const unsigned char *const *ppucNextFreeElement = static_cast<const unsigned char *const *>(static_cast<const void *>(pucNextFreeElement)); // RULE-EXCEPTION: casts, the free list is stored in the free elements
                    pucNextFreeElement = *ppucNextFreeElement;
                }
                m_pxCurrentNode = m_pxCurrentNode->m_pxNextNode;
                uNodeItr++;
            }
            m_pxCurrentNode = xMemPool.m_pxHeadOfPoolList;

            if (m_pxCurrentNode != NULL && (m_pucUsedNodeBitList[0] & 1)) {

                m_pucCurrentElement = m_pxCurrentNode->m_pucMemoryPool;
            }
            else {

                Next();
            }
        }
    }

    // match: 0x0143D9C0
    ~Asura_ResizingMempool_ConstIterator() {
        if (m_pucUsedNodeBitList != NULL) {

            delete[] m_pucUsedNodeBitList;
        }
    }

    // match: 0x0143DA40
    bool Done() const {
        return m_pucCurrentElement == NULL;
    }

    // match: 0x0143DA90
    bool Next() {
        m_pucCurrentElement = NULL;
        m_uCurrentElementIndexInPool++;
        while (m_pucCurrentElement == NULL && m_pxCurrentNode != NULL) {

            if (m_uCurrentElementIndexInPool < m_xMemPool.m_uNumElementsPerPool) {

                unsigned int uAbsoluteElementIndex = m_uCurrentNodeIndex * m_xMemPool.m_uNumElementsPerPool + m_uCurrentElementIndexInPool;
                unsigned int uCharIndex = uAbsoluteElementIndex / 8;
                unsigned int uBitIndex = uAbsoluteElementIndex - uCharIndex * 8;

                if (m_pucUsedNodeBitList[uCharIndex] & (1 << uBitIndex)) {

                    m_pucCurrentElement = m_pxCurrentNode->m_pucMemoryPool + m_uCurrentElementIndexInPool * m_xMemPool.m_uElementSize;
                }
                else {

                    m_uCurrentElementIndexInPool++;
                }
            }
            else {

                m_pxCurrentNode = m_pxCurrentNode->m_pxNextNode;
                m_uCurrentNodeIndex++;
                m_uCurrentElementIndexInPool = 0;
            }
        }
        return !Done();
    }

    // match: 0x01881D90
    const void *GetCurrent() const {
        return m_pucCurrentElement;
    }

private:
    const Asura_ResizingMempool &m_xMemPool;
    const Asura_ResizingMempool_Node *m_pxCurrentNode;
    unsigned int m_uCurrentNodeIndex;
    const unsigned char *m_pucCurrentElement;
    unsigned int m_uCurrentElementIndexInPool;
    unsigned char *m_pucUsedNodeBitList;
};






template<class T>
class Asura_TrackingHandlePool_Node {
public:
    // match: 0x011DC1A0
    static Asura_TrackingHandlePool_Node *Create(unsigned int uNumberOfElementsPerPool, int iStartHandle) {
        Asura_TrackingHandlePool_Node *pxNode = new Asura_TrackingHandlePool_Node;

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
    // match: 0x011DC430
    Asura_TrackingHandlePool_Node() {

        m_pxElementPool = NULL;
        m_pxHandleList = NULL;
        m_pxNextNode = NULL;
    }

    // match: 0x011DBF40
    ~Asura_TrackingHandlePool_Node() {
        delete[] m_pxElementPool;
        delete m_pxHandleList;
        delete m_pxNextNode;
    }
    // match: 0x011DC060
    int Allocate()
    {
        int iHandle = -1;

        if (m_pxHandleList->GetNewHandle(iHandle)) {

            iHandle += m_iLowestHandle;
        }

        return iHandle;
    }
    // match: 0x011DC120
    void Deallocate(int iHandle)
    {
        m_pxHandleList->ReleaseHandle(iHandle - m_iLowestHandle);
    }
    // match: 0x011E0580
    T *GetPointer(int iHandle)
    {
        iHandle -= m_iLowestHandle;
        ASURA_ASSERT(m_pxHandleList->IsValidHandle(iHandle), "Bad handle in tracking handle pool!");

        return m_pxHandleList->IsActiveHandle(iHandle) ? &m_pxElementPool[iHandle] : NULL;
    }
    // match: 0x01027170
    void Traverse(void (__cdecl *pfnCallback)(T *))
    {
        Asura_Tracking_Handle_List_Iterator xTraversePosition = m_pxHandleList->GetIterator();
        xTraversePosition.Begin();

        while (!xTraversePosition.End()) {

            pfnCallback(&m_pxElementPool[xTraversePosition.GetCurrentHandle()]);
            xTraversePosition.Next();
        }
    }
    // match: 0x01027270
    void Traverse(void (__cdecl *pfnCallback)(T *, void *), void *pData)
    {
        Asura_Tracking_Handle_List_Iterator xTraversePosition = m_pxHandleList->GetIterator();
        xTraversePosition.Begin();

        while (!xTraversePosition.End()) {

            pfnCallback(&m_pxElementPool[xTraversePosition.GetCurrentHandle()], pData);
            xTraversePosition.Next();
        }
    }

    T *m_pxElementPool;
    Asura_Tracking_Handle_List *m_pxHandleList;
    int m_iLowestHandle;
    Asura_TrackingHandlePool_Node *m_pxNextNode;
};





template<class T>
class Asura_TrackingHandlePool_Iterator {
public:
    Asura_TrackingHandlePool_Iterator(const Asura_TrackingHandlePool_Iterator &);





    // match: 0x011DBEC0
    Asura_TrackingHandlePool_Iterator(Asura_TrackingHandlePool<T> *pxObjectToIterate)
    {

        m_pxObjectToIterate = pxObjectToIterate;
        m_pxCurrentNode = m_pxObjectToIterate->m_pxHeadOfPoolList;
        m_iCurrentHandle = -1;
    }

    Asura_TrackingHandlePool_Iterator();




    // match: 0x011DDC20
    void Begin()
    {
        m_pxCurrentNode = NULL;
        m_pxCurrentPointer = NULL;
        if (!m_pxObjectToIterate->m_pxHeadOfPoolList) {

            return;
        }
        m_pxCurrentNode = m_pxObjectToIterate->m_pxHeadOfPoolList;


        while (m_pxCurrentNode) {

            m_xHandleListIterator = m_pxCurrentNode->m_pxHandleList->GetIterator();
            m_xHandleListIterator.Begin();
            if (!m_xHandleListIterator.End()) {

                m_iCurrentHandle = m_xHandleListIterator.GetCurrentHandle();
                m_pxCurrentPointer = &m_pxCurrentNode->m_pxElementPool[m_iCurrentHandle];
                break;
            } else {


                m_pxCurrentNode = m_pxCurrentNode->m_pxNextNode;
            }
        }
    }
    // match: 0x011DD950
    bool End() const
    {
        return !m_pxCurrentNode || m_xHandleListIterator.End();
    }
    // match: 0x011DD7B0
    void Next()
    {
        m_xHandleListIterator.Next();
        while (m_xHandleListIterator.End()) {

            m_pxCurrentNode = m_pxCurrentNode->m_pxNextNode;
            if (!m_pxCurrentNode) {

                return;
            }

            m_xHandleListIterator = m_pxCurrentNode->m_pxHandleList->GetIterator();
            m_xHandleListIterator.Begin();
        }

        m_iCurrentHandle = m_xHandleListIterator.GetCurrentHandle();
        m_pxCurrentPointer = &m_pxCurrentNode->m_pxElementPool[m_iCurrentHandle];
    }
    // match: 0x01116300
    int GetCurrentHandle() const
    {
        return m_iCurrentHandle + m_pxCurrentNode->m_iLowestHandle;
    }
    // match: 0x011DD9E0
    T *GetCurrentPointer() const
    {
        return m_pxCurrentPointer;
    }

    // match: 0x011DD8B0
    bool Done() const { return End(); }
    // match: 0x011DD900
    T *GetCurrent() const { return GetCurrentPointer(); }
    // match: 0x011DDBD0
    void Restart() { Begin(); }
private:
    Asura_TrackingHandlePool<T> *m_pxObjectToIterate;
    Asura_TrackingHandlePool_Node<T> *m_pxCurrentNode;
    Asura_Tracking_Handle_List_Iterator m_xHandleListIterator;
    int m_iCurrentHandle;
    T *m_pxCurrentPointer;
};

template<class T> class Asura_TrackingHandlePool {
public:
    typedef Asura_TrackingHandlePool_Iterator<T> Iterator;

    // match: 0x011DB920
    Asura_TrackingHandlePool(unsigned int uNumberOfElementsPerPool, int iStartHandle)
    {

        m_pxHeadOfPoolList = NULL;
        m_uNumberOfElementsPerPool = uNumberOfElementsPerPool;
        m_iStartHandle = iStartHandle;
    }
    // match: 0x011DB980
    ~Asura_TrackingHandlePool()
    {
        delete m_pxHeadOfPoolList;
    }
    // match: 0x011DBA20
    Iterator GetIterator()
    {
        return Iterator(this);
    }
    // match: 0x011DBA80
    void Reset()
    {
        delete m_pxHeadOfPoolList;
        m_pxHeadOfPoolList = NULL;
    }
    // match: 0x011DBB20
    int Allocate()
    {
        Asura_TrackingHandlePool_Node<T> *pxNode = m_pxHeadOfPoolList;


        while (pxNode) {

            const int iHandle = pxNode->Allocate();


            if (iHandle != -1) {

                return iHandle;
            }


            pxNode = pxNode->m_pxNextNode;
        }


        if (AddANewPool()) {

            return m_pxHeadOfPoolList->Allocate();
        } else {


            return -1;
        }
    }
    // match: 0x011DBBD0
    void Deallocate(const int iHandle)
    {
        if (iHandle == -1) {

            ASURA_ASSERT(false, "Invalid handle");
            return;
        }


        Asura_TrackingHandlePool_Node<T> *pxNode = FindNodeWithHandle(iHandle);
        if (pxNode) {

            pxNode->Deallocate(iHandle);
        } else {


            ASURA_ASSERT(false, "Handle does not correspond to any in list");
        }
    }

    // match: 0x011DFF10
    T *GetPointer(const int iHandle)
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
    bool ContainsHandle(int);
    // match: 0x01026A00
    void Traverse(void (__cdecl *pfnCallback)(T *))
    {
        Asura_TrackingHandlePool_Node<T> *pxNode = m_pxHeadOfPoolList;

        while (pxNode) {

            pxNode->Traverse(pfnCallback);

            pxNode = pxNode->m_pxNextNode;
        }
    }
    // match: 0x01026A80
    void Traverse(void (__cdecl *pfnCallback)(T *, void *), void *pData)
    {
        Asura_TrackingHandlePool_Node<T> *pxNode = m_pxHeadOfPoolList;

        while (pxNode) {

            pxNode->Traverse(pfnCallback, pData);

            pxNode = pxNode->m_pxNextNode;
        }
    }
private:







    // match: 0x011DBD80
    bool AddANewPool()
    {

        int iLowestHandle = m_iStartHandle;

        Asura_TrackingHandlePool_Node<T> *pxNode = m_pxHeadOfPoolList;

        while (pxNode) {

            if (pxNode->m_iLowestHandle == iLowestHandle) {

                iLowestHandle += m_uNumberOfElementsPerPool;
                pxNode = m_pxHeadOfPoolList;
            } else {


                pxNode = pxNode->m_pxNextNode;
            }
        }



        pxNode = Asura_TrackingHandlePool_Node<T>::Create(m_uNumberOfElementsPerPool, iLowestHandle);

        if (!pxNode) {


            ASURA_ASSERT(false, "Out of memory!");

            return false;
        }


        pxNode->m_pxNextNode = m_pxHeadOfPoolList;
        m_pxHeadOfPoolList = pxNode;

        return true;
    }

    // match: 0x011E0290
    Asura_TrackingHandlePool_Node<T> *FindNodeWithHandle(const int iHandle) const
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
    friend class Asura_TrackingHandlePool_Iterator<T>;
    Asura_TrackingHandlePool_Node<T> *m_pxHeadOfPoolList;
    unsigned int m_uNumberOfElementsPerPool;
    int m_iStartHandle;
};
