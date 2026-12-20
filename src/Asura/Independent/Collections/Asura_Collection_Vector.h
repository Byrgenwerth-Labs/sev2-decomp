#pragma once

#include <new>
#include "Collections/Asura_Collection.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"

template <class T>
class Asura_Collection_Vector : public Asura_Collection {
    friend class Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T> >;
    friend class Asura_Iterator_RandomAccess<Asura_Collection_Vector<T> >;
public:
    typedef Asura_Collection_Vector<T> THIS_CLASS;
    typedef Asura_Collection PARENT;
    typedef T DataType;
    typedef T SerialisationDataType;
    typedef Asura_Iterator_RandomAccess<THIS_CLASS> Iterator;
    typedef Asura_ConstIterator_RandomAccess<THIS_CLASS> ConstIterator;
    typedef Asura_ConstIterator_RandomAccess<THIS_CLASS> SaveIterator;

    Asura_Collection_Vector(const Asura_Collection_Vector<T> &xOther);
    Asura_Collection_Vector(const unsigned int, Asura_CollectionHelper_Allocation * = 0);
    Asura_Collection_Vector(Asura_CollectionHelper_Allocation *pxAllocator = 0);
    ~Asura_Collection_Vector();
    Asura_Collection_Vector<T> &operator=(const Asura_Collection_Vector<T> &xOther);
    bool operator==(const Asura_Collection_Vector<T> &) const;

    bool Reserve(const unsigned int uCapacity);
    void Release();
    bool PushBack(const T &xData);
    bool PushFront(const T &);
    bool Insert(const T &xData);
    bool InsertIndex(const unsigned int uIndex, const T &xData);
    void Clear();
    bool PopBack();
    bool PopFront();
    const T &operator[](const unsigned int uIndex) const;
    T &operator[](const unsigned int);
    bool IsIndexValid(const unsigned int uIndex) const;
    unsigned int GetSize() const;
    unsigned int GetCapacity() const;
    bool IsEmpty() const;
    bool IsFull() const;
    ConstIterator GetBegin() const;
    Iterator GetBegin();
    ConstIterator GetEnd() const;
    Iterator GetEnd();
    Iterator BeginIteration();
    ConstIterator BeginIteration() const;

private:
    T *InsertIndexReturningData(const unsigned int uIndex, const T &xData);
    T *GetPointerToBegin();
    const T *GetPointerToBegin() const;
    T *Allocate(const unsigned int uCapacity);
    void Deallocate(T *&pxDataArray);
    static T *ElementConstructor(T *pxArray, const unsigned int uIndex, const T &xData);
    static T *ElementDestructor(T *pxArray, const unsigned int uIndex);

    unsigned int m_uCapacity;
    unsigned int m_uSize;
    T *m_pxData;
};



































































































// match: 0x01210640
template <class T>
inline const T &Asura_Collection_Vector<T>::operator[](const unsigned int uIndex) const
{ ASURA_ASSERT(IsIndexValid(uIndex), "Index out of range"); return m_pxData[uIndex]; }











// match: 0x01210A10
template <class T>
inline bool Asura_Collection_Vector<T>::IsIndexValid(const unsigned int uIndex) const
{ return uIndex < m_uSize; }

// match: 0x00C4A5D0
template <class T>
inline unsigned int Asura_Collection_Vector<T>::GetSize() const { return m_uSize; }
// match: 0x012116D0
template <class T>
inline unsigned int Asura_Collection_Vector<T>::GetCapacity() const { return m_uCapacity; }
// match: 0x00C49D20
template <class T>
inline bool Asura_Collection_Vector<T>::IsFull() const { return m_uSize == m_uCapacity; }

// match: 0x00D4F020
template <class T>
inline typename Asura_Collection_Vector<T>::Iterator Asura_Collection_Vector<T>::BeginIteration() { return GetBegin(); }


































// match: 0x00D4F400
template <class T>
inline T *Asura_Collection_Vector<T>::GetPointerToBegin()
{ return m_pxData; }
// match: 0x01211A40
template <class T>
inline const T *Asura_Collection_Vector<T>::GetPointerToBegin() const
{ return m_pxData; }


















// match: 0x01211410
template <class T>
Asura_Collection_Vector<T>::Asura_Collection_Vector(Asura_CollectionHelper_Allocation *pxAllocator)
    : PARENT(pxAllocator), m_uCapacity(0), m_uSize(0), m_pxData(NULL)
{
}


























// match: 0x012112F0
template <class T>
Asura_Collection_Vector<T>::Asura_Collection_Vector(const Asura_Collection_Vector<T> &xOther)
    : PARENT(xOther), m_uCapacity(0), m_uSize(0), m_pxData(NULL)
{
    Reserve(xOther.GetCapacity());
    for (ConstIterator xIterator = xOther.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {
        PushBack(xIterator.GetData());
    }
}

// match: 0x01211490
template <class T>
Asura_Collection_Vector<T>::~Asura_Collection_Vector()
{
    Release();
}

// match: 0x012114F0
template <class T>
Asura_Collection_Vector<T> &Asura_Collection_Vector<T>::operator=(const Asura_Collection_Vector<T> &xOther)
{
    if (this != &xOther) {
        Clear();
        Reserve(xOther.GetCapacity());
        for (ConstIterator xIterator = xOther.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {
            PushBack(xIterator.GetData());
        }
    }
    return *this;
}











































// match: 0x00C48040
template <class T>
bool Asura_Collection_Vector<T>::Reserve(const unsigned int uCapacity)
{
    if (uCapacity > m_uCapacity) {
        T *pxNewData = Allocate(uCapacity);
        if (pxNewData == NULL) {
            return false;
        } else {
            for (unsigned int u = 0; u < m_uSize; u++) {
                ElementConstructor(pxNewData, u, m_pxData[u]);
                ElementDestructor(m_pxData, u);
            }
            Deallocate(m_pxData);
            m_pxData = pxNewData;
            m_uCapacity = uCapacity;
            return true;
        }
    } else {
        return true;
    }
}




















// match: 0x01211830
template <class T>
void Asura_Collection_Vector<T>::Release()
{
    Clear();
    Deallocate(m_pxData);
    m_uCapacity = 0;
}
// match: 0x00D4F570
template <class T>
typename Asura_Collection_Vector<T>::Iterator Asura_Collection_Vector<T>::GetBegin()
{
    return Asura_CollectionIterator_Factory<Iterator>::Create(*this, GetPointerToBegin());
}














// match: 0x012118A0
template <class T>
typename Asura_Collection_Vector<T>::ConstIterator Asura_Collection_Vector<T>::GetBegin() const
{
    return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this, GetPointerToBegin());
}















// match: 0x00C4DCF0
template <class T>
T *Asura_Collection_Vector<T>::InsertIndexReturningData(const unsigned int uIndex, const T &xData)
{











    if (m_uSize >= m_uCapacity) {
        ASURA_ASSERT(false, "Array size has reached capacity");
        return NULL;
    } else {
        if (uIndex <= m_uSize) {
            if (uIndex < m_uSize) {
                Asura_CollectionHelper_Algorithms::Shift<T *, T>(m_pxData, m_uCapacity, uIndex, m_uSize, 1);
            }
            m_uSize++;
            return ElementConstructor(m_pxData, uIndex, xData);
        } else {











            ASURA_ASSERT(false, "Unexpected index for insertion.");
            return NULL;
        }
    }
}




// match: 0x00C4CE30
template <class T>
bool Asura_Collection_Vector<T>::InsertIndex(const unsigned int uIndex, const T &xData)
{
    T *pxElement = InsertIndexReturningData(uIndex, xData);
    return pxElement != NULL;
}




















// match: 0x00C48160
template <class T>
bool Asura_Collection_Vector<T>::PushBack(const T &xData)
{








    if (IsFull()) {
        ASURA_ASSERT(false, "Array size has reached capacity");
        return false;
    } else {

        const T *pxElement = ElementConstructor(m_pxData, m_uSize++, xData);

        return pxElement != NULL;
    }
}








// match: 0x00C4A610
template <class T>
bool Asura_Collection_Vector<T>::Insert(const T &xData)
{
    return InsertIndex(m_uSize, xData);
}



























































































































// match: 0x00C48270
template <class T>
void Asura_Collection_Vector<T>::Clear()
{
    for (unsigned int u = 0; u < m_uSize; u++) {
        ElementDestructor(m_pxData, u);
    }
    m_uSize = 0;
}


















































// match: 0x00C4A670
template <class T>
T *Asura_Collection_Vector<T>::Allocate(const unsigned int uCapacity)
{
    T *pxDataArray;

    if (m_pxAllocator == NULL) {

        const unsigned int uNumBytes = uCapacity * sizeof(T);


        pxDataArray = static_cast<T *>(static_cast<void *>(new unsigned char[uNumBytes]));
    } else {


        m_pxAllocator->AllocateArray<T>(pxDataArray, uCapacity);
    }


    return pxDataArray;
}


// match: 0x00C4A760
template <class T>
void Asura_Collection_Vector<T>::Deallocate(T *&pxDataArray)
{
    if (m_pxAllocator == NULL) {
        unsigned char *pucData = static_cast<unsigned char *>(static_cast<void *>(pxDataArray));
        delete[] pucData;
    } else {
        m_pxAllocator->DeallocateArray<T>(pxDataArray);
    }
    pxDataArray = NULL;
}










#include "Core/Asura_MemoryManagement_DebugOff.h"
// match: 0x00C4A800
template <class T>
T *Asura_Collection_Vector<T>::ElementConstructor(T *pxArray, const unsigned int uIndex, const T &xData)
{
    T *pxData = &pxArray[uIndex];
    new (pxData) T(xData);
    return pxData;
}
#include "Core/Asura_MemoryManagement_DebugOn.h"

// match: 0x00C4A8D0
template <class T>
T *Asura_Collection_Vector<T>::ElementDestructor(T *pxArray, const unsigned int uIndex)
{
    T *pxData = &pxArray[uIndex];
    pxData->~T();
    return pxData;
}






























namespace Asura_CollectionHelper_Serialisation {
namespace Implementation {
template <class T>
struct BeginReadingCollection<Asura_Collection_Vector<T> > {
    // match: 0x00C4A4C0
    bool operator()(Asura_Collection_Vector<T> &xCollection, const unsigned int uNumElements)
    {
        const unsigned int uCurrentSize = xCollection.GetSize();
        xCollection.Reserve(uCurrentSize + uNumElements);
        return true;
    }
};
} // namespace Implementation
} // namespace Asura_CollectionHelper_Serialisation
