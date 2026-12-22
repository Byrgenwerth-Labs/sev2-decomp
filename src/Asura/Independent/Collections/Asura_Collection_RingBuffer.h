#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Iterator_RingBuffer.h"
#include <new>
#ifdef new
#define ASURA_RINGBUFFER_RESTORE_DEBUG_NEW
#include "Core/Asura_MemoryManagement_DebugOff.h"
#endif

class Asura_CollectionHelper_Allocation;
struct Asura_CollectionTag_UnsortedData;

template <typename T>
class Asura_Collection_RingBuffer : public Asura_Collection {
public:
    typedef Asura_Collection PARENT;
    typedef Asura_Collection_RingBuffer<T> THIS_CLASS;
    typedef T DataType;
    typedef Asura_CollectionTag_UnsortedData CategoryType;
    typedef Asura_Iterator_RingBuffer<Asura_Collection_RingBuffer<T> > Iterator;
    typedef Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > ConstIterator;
    typedef Asura_ConstIterator_RingBuffer<Asura_Collection_RingBuffer<T> > SaveIterator;
    Asura_Collection_RingBuffer(const Asura_Collection_RingBuffer<T> &);
    Asura_Collection_RingBuffer(const unsigned int, Asura_CollectionHelper_Allocation *pxAllocator = 0);
    Asura_Collection_RingBuffer(Asura_CollectionHelper_Allocation *pxAllocator = 0);
    ~Asura_Collection_RingBuffer();
    Asura_Collection_RingBuffer<T> &operator=(const Asura_Collection_RingBuffer<T> &);
    bool Reserve(const unsigned int);
    void Release();
    bool PushFront(typename Asura_Collection_Param<T>::Type);
    bool PushBack(typename Asura_Collection_Param<T>::Type);
    void PushFrontForce(typename Asura_Collection_Param<T>::Type);
    void PushBackForce(typename Asura_Collection_Param<T>::Type);
    void Clear();
    bool PopBack();
    bool PopFront();
    const T *GetBack() const;
    T *GetBack();
    const T *GetFront() const;
    T *GetFront();
    T &operator[](const unsigned int);





































































    // match: 0x01265C90
    const T &operator[](const unsigned int uIndex) const { ASURA_ASSERT(IsIndexValid(uIndex), "Index out of range"); return m_pxData[(m_uFront + uIndex) % m_uCapacity]; }



    // match: 0x01265770
    unsigned int GetSize() const { return m_uSize; }
    // match: 0x012B2510
    unsigned int GetCapacity() const { return m_uCapacity; }
    // match: 0x012657B0
    bool IsEmpty() const { return m_uSize == 0; }
    // match: 0x01265800
    bool IsFull() const { return m_uSize == m_uCapacity; }
    // match: 0x01265D60
    bool IsIndexValid(const unsigned int uIndex) const { return uIndex < m_uSize; }
    bool Contains(typename Asura_Collection_Param<T>::Type) const;
    Iterator GetBegin();
    Iterator GetEnd();
    ConstIterator GetBegin() const;
    ConstIterator GetEnd() const;
    ConstIterator BeginIteration() const;
    Iterator BeginIteration();
    ConstIterator BeginSaveIteration() const;

private:
    T *m_pxData;
    unsigned int m_uCapacity;
    unsigned int m_uSize;
    unsigned int m_uFront;
    unsigned int m_uBack;
    void Increment(unsigned int &) const;
    void Decrement(unsigned int &) const;
    void *AllocBuffer(const unsigned int);
    void DeallocBuffer(T *&, const unsigned int);
    void ElementConstruct(T *, typename Asura_Collection_Param<T>::Type);
    void ElementDestruct(T *);
};





















































// match: 0x0128DF20
template <typename T>
inline Asura_Collection_RingBuffer<T>::Asura_Collection_RingBuffer(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator)
    : PARENT(pxAllocator), m_pxData(NULL), m_uCapacity(0u), m_uSize(0u), m_uFront(0u), m_uBack(0u)
{
    Reserve(uCapacity);
}








// match: 0x0128DE70
template <typename T>
inline Asura_Collection_RingBuffer<T>::Asura_Collection_RingBuffer(const Asura_Collection_RingBuffer<T> &xOther)
    : PARENT(xOther), m_pxData(NULL), m_uCapacity(0u), m_uSize(0u), m_uFront(0u), m_uBack(0u)
{
    operator=(xOther);
}



// match: 0x0128DFD0
template <typename T>
inline Asura_Collection_RingBuffer<T>::~Asura_Collection_RingBuffer()
{
    Release();
}



// match: 0x012B1890
template <typename T>
inline Asura_Collection_RingBuffer<T> &Asura_Collection_RingBuffer<T>::operator=(const Asura_Collection_RingBuffer<T> &xOther)
{
    if (&xOther != this) {


        Clear();
        Reserve(xOther.GetCapacity());


        for (ConstIterator xIterator = xOther.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {

            PushBack(xIterator.GetData());
        }
    }

    return *this;
}




// match: 0x012B1990
template <typename T>
inline bool Asura_Collection_RingBuffer<T>::Reserve(unsigned int uNewCapacity)
{
    if (uNewCapacity <= m_uCapacity) {

        return true;
    }
    else {

        T *pxNewData = static_cast<T *>(AllocBuffer(uNewCapacity));
        ASURA_ASSERTF(pxNewData, "Asura_Collection_RingBuffer::Reserve failed to reserve %d objects of size %d", uNewCapacity, sizeof(T));
        if (pxNewData == NULL) {

            return false;
        }
        else {

            for (unsigned int u = 0u; u < m_uSize; ++u) {

                ElementConstruct(&pxNewData[u], m_pxData[(m_uBack + u) % m_uCapacity]); // BUG: the oldest element is at m_uFront, not m_uBack
                ElementDestruct(&m_pxData[(m_uBack + u) % m_uCapacity]);
            }
            DeallocBuffer(m_pxData, m_uCapacity);

            m_pxData = pxNewData;
            m_uCapacity = uNewCapacity;
            m_uFront = 0u;
            m_uBack = (m_uSize == 0u) ? 0u : m_uSize - 1u;

            return true;
        }
    }
}



// match: 0x012B1BA0
template <typename T>
inline void Asura_Collection_RingBuffer<T>::Release()
{
    Clear();
    DeallocBuffer(m_pxData, m_uCapacity);

    m_uCapacity = 0u;
}



// match: 0x0128E6F0
template <typename T>
inline typename Asura_Collection_RingBuffer<T>::Iterator Asura_Collection_RingBuffer<T>::GetBegin()
{
    return Iterator(*this, 0u);
}
// match: 0x0128E7C0
template <typename T>
inline typename Asura_Collection_RingBuffer<T>::Iterator Asura_Collection_RingBuffer<T>::GetEnd()
{
    return Iterator(*this, GetSize());
}
// match: 0x0128E690
template <typename T>
inline typename Asura_Collection_RingBuffer<T>::ConstIterator Asura_Collection_RingBuffer<T>::GetBegin() const
{
    return ConstIterator(*this, 0u);
}
// match: 0x0128E750
template <typename T>
inline typename Asura_Collection_RingBuffer<T>::ConstIterator Asura_Collection_RingBuffer<T>::GetEnd() const
{
    return ConstIterator(*this, GetSize());
}









// match: 0x0128E0F0
template <typename T>
inline bool Asura_Collection_RingBuffer<T>::PushBack(typename Asura_Collection_Param<T>::Type xData)
{
    if (IsFull()) {

        return false;
    }
    else {

        if (!IsEmpty()) {

            Increment(m_uBack);
        }
        ElementConstruct(&m_pxData[m_uBack], xData);
        ++m_uSize;

        return true;
    }
}
// match: 0x0128E280
template <typename T>
inline void Asura_Collection_RingBuffer<T>::PushBackForce(typename Asura_Collection_Param<T>::Type xData)
{
    if (!IsEmpty()) {

        Increment(m_uBack);
    }
    ElementConstruct(&m_pxData[m_uBack], xData);

    if (IsFull()) {

        Increment(m_uFront);
    }
    else {

        ++m_uSize;
    }
}
// match: 0x0128E030
template <typename T>
inline bool Asura_Collection_RingBuffer<T>::PushFront(typename Asura_Collection_Param<T>::Type xData)
{
    if (IsFull()) {

        return false;
    }
    else {

        if (!IsEmpty()) {

            Decrement(m_uFront);
        }
        ElementConstruct(&m_pxData[m_uFront], xData);
        ++m_uSize;
        return true;
    }
}
// match: 0x0128E1B0
template <typename T>
inline void Asura_Collection_RingBuffer<T>::PushFrontForce(typename Asura_Collection_Param<T>::Type xData)
{
    if (!IsEmpty()) {

        Decrement(m_uFront);
    }
    ElementConstruct(&m_pxData[m_uFront], xData);

    if (IsFull()) {

        Decrement(m_uBack);
    }
    else {

        ++m_uSize;
    }
}



// match: 0x0128E350
template <typename T>
inline void Asura_Collection_RingBuffer<T>::Clear()
{
    if (IsEmpty()) {

        return;
    }


    for (unsigned int u = 0u; u < m_uSize; ++u) {

        ElementDestruct(&m_pxData[(m_uBack + u) % m_uCapacity]); // BUG: from m_uBack, not m_uFront
    }

    m_uFront = m_uBack = 0u;
    m_uSize = 0u;
}
// match: 0x0128E430
template <typename T>
inline bool Asura_Collection_RingBuffer<T>::PopBack()
{
    if (IsEmpty()) {

        return false;
    }
    else {

        ElementDestruct(&m_pxData[m_uBack]);
        --m_uSize;
        if (!IsEmpty()) {

            Decrement(m_uBack);
        }
        return true;
    }
}
// match: 0x0128E4F0
template <typename T>
inline bool Asura_Collection_RingBuffer<T>::PopFront()
{
    if (IsEmpty()) {

        return false;
    }
    else {

        ElementDestruct(&m_pxData[m_uFront]);
        --m_uSize;
        if (!IsEmpty()) {

            Increment(m_uFront);
        }

        return true;
    }
}










// match: 0x0128E5B0
template <typename T>
inline T *Asura_Collection_RingBuffer<T>::GetBack()
{
    if (IsEmpty()) {

        return NULL;
    }
    return &m_pxData[m_uBack];
}










// match: 0x0128E620
template <typename T>
inline T *Asura_Collection_RingBuffer<T>::GetFront()
{
    if (IsEmpty()) {

        return NULL;
    }
    return &m_pxData[m_uFront];
}

// match: 0x012B1C20
template <typename T>
inline void Asura_Collection_RingBuffer<T>::Increment(unsigned int &uIndex) const
{
    if (uIndex == m_uCapacity - 1u) {

        uIndex = 0u;
    }
    else {

        ++uIndex;
    }
}
// match: 0x012B1C90
template <typename T>
inline void Asura_Collection_RingBuffer<T>::Decrement(unsigned int &uIndex) const
{
    if (uIndex == 0u) {

        uIndex = m_uCapacity - 1u;
    }
    else {

        --uIndex;
    }
}
// match: 0x012C78D0
template <typename T>
inline void *Asura_Collection_RingBuffer<T>::AllocBuffer(unsigned int uCapacity)
{
    T *pxDataArray;


    if (m_pxAllocator == NULL) {

        const unsigned int uNumBytes = uCapacity * sizeof(T);


        pxDataArray = reinterpret_cast<T *>(new (__FILE__, __LINE__, 0) unsigned char[uNumBytes]); // RULE-EXCEPTION: R4, raw byte buffer allocation for placement-new ring buffer storage
    }
    else {

        m_pxAllocator->AllocateArray<T>(pxDataArray, uCapacity);
    }

    return pxDataArray;
}
// match: 0x012C79C0
template <typename T>
inline void Asura_Collection_RingBuffer<T>::DeallocBuffer(T *&pxVoid, unsigned int uSize)
{
    if (pxVoid == NULL) {

        return;
    }

    if (m_pxAllocator == NULL) {

        unsigned char *pucData = reinterpret_cast<unsigned char *>(pxVoid); // RULE-EXCEPTION: R4, raw byte buffer deallocation for placement-new ring buffer storage


        delete [] pucData;
    }
    else {

        m_pxAllocator->DeallocateArray<T>(pxVoid);
    }
    pxVoid = NULL;
}

// match: 0x012B1D00
template <typename T>
inline void Asura_Collection_RingBuffer<T>::ElementConstruct(T *pxVoid, typename Asura_Collection_Param<T>::Type xData)
{



    new (pxVoid) T(xData);


}
// match: 0x012B1DA0
template <typename T>
inline void Asura_Collection_RingBuffer<T>::ElementDestruct(T *pxData)
{
    pxData->~T();
}

#ifdef ASURA_RINGBUFFER_RESTORE_DEBUG_NEW
#undef ASURA_RINGBUFFER_RESTORE_DEBUG_NEW
#include "Core/Asura_MemoryManagement_DebugOn.h"
#endif
