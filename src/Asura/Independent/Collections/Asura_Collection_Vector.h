#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include <new>
#ifdef new
#define ASURA_VECTOR_RESTORE_DEBUG_NEW
#include "Core/Asura_MemoryManagement_DebugOff.h"
#endif
// guess: parameter-passing trait matching PDB's by-value for scalars/pointers and const-ref for aggregates.
template <class T> struct Asura_Collection_Vector_Param { typedef const T &Type; };
template <class T> struct Asura_Collection_Vector_Param<T *> { typedef T *const Type; };
template <> struct Asura_Collection_Vector_Param<bool> { typedef const bool Type; };
template <> struct Asura_Collection_Vector_Param<char> { typedef const char Type; };
template <> struct Asura_Collection_Vector_Param<unsigned char> { typedef const unsigned char Type; };
template <> struct Asura_Collection_Vector_Param<short> { typedef const short Type; };
template <> struct Asura_Collection_Vector_Param<unsigned short> { typedef const unsigned short Type; };
template <> struct Asura_Collection_Vector_Param<int> { typedef const int Type; };
template <> struct Asura_Collection_Vector_Param<unsigned int> { typedef const unsigned int Type; };
template <> struct Asura_Collection_Vector_Param<long> { typedef const long Type; };
template <> struct Asura_Collection_Vector_Param<unsigned long> { typedef const unsigned long Type; };
template <> struct Asura_Collection_Vector_Param<float> { typedef const float Type; };
template <> struct Asura_Collection_Vector_Param<double> { typedef const double Type; };
template <typename T> class Asura_ConstReferenceWrapper;
template <typename T> struct Asura_Collection_Vector_Param<Asura_ConstReferenceWrapper<T> > { typedef Asura_ConstReferenceWrapper<T> Type; };

template <class T>
class Asura_Collection_Vector : public Asura_Collection {
    friend class Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T> >;
    friend class Asura_Iterator_RandomAccess<Asura_Collection_Vector<T> >;
public:
    typedef Asura_Collection_Vector<T> THIS_CLASS;
    typedef Asura_Collection PARENT;
    typedef T DataType;
    typedef T SerialisationDataType;
    typedef Asura_CollectionTag_UnsortedData CategoryType;
    typedef Asura_Iterator_RandomAccess<THIS_CLASS> Iterator;
    typedef Asura_ConstIterator_RandomAccess<THIS_CLASS> ConstIterator;
    typedef Asura_ConstIterator_RandomAccess<THIS_CLASS> SaveIterator;


    Asura_Collection_Vector(const Asura_Collection_Vector<T> &xOther);
    Asura_Collection_Vector(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator = 0);
    Asura_Collection_Vector(Asura_CollectionHelper_Allocation *pxAllocator = 0);
    ~Asura_Collection_Vector();
    Asura_Collection_Vector<T> &operator=(const Asura_Collection_Vector<T> &xOther);
    bool operator==(const Asura_Collection_Vector<T> &xOther) const;

    bool Reserve(const unsigned int uCapacity);
    void Release();
    bool PushBack(typename Asura_Collection_Vector_Param<T>::Type xData);
    bool PushFront(typename Asura_Collection_Vector_Param<T>::Type xData);
    bool Insert(typename Asura_Collection_Vector_Param<T>::Type xData);
    bool Insert(Iterator &xIterator, typename Asura_Collection_Vector_Param<T>::Type xData);
    bool InsertIndex(const unsigned int uIndex, typename Asura_Collection_Vector_Param<T>::Type xData);
    Iterator InsertIndexReturningIterator(const unsigned int uIndex, typename Asura_Collection_Vector_Param<T>::Type xData);
    bool Erase(Iterator &xIterator);
    bool EraseIndex(const unsigned int uIndex);
    void Clear();
    bool PopBack();
    bool PopFront();
    Iterator FindIterator(typename Asura_Collection_Vector_Param<T>::Type xTarget);
    ConstIterator FindIterator(typename Asura_Collection_Vector_Param<T>::Type xTarget) const;
    bool FindAndErase(typename Asura_Collection_Vector_Param<T>::Type xData);
    Iterator InsertReturningIterator(typename Asura_Collection_Vector_Param<T>::Type xData);
    Iterator Assign(const unsigned int uSize, typename Asura_Collection_Vector_Param<T>::Type xData);
































































































    // match: 0x0102D050
    T &operator[](const unsigned int uIndex) { ASURA_ASSERT(IsIndexValid(uIndex), "Index out of range"); return m_pxData[uIndex]; } // match: 0x00D22D70
    const T &operator[](const unsigned int uIndex) const { ASURA_ASSERT(IsIndexValid(uIndex), "Index out of range"); return m_pxData[uIndex]; }














    // match: 0x00D22FD0
    bool IsIndexValid(const unsigned int uIndex) const { return uIndex < m_uSize; }



    // match: 0x00D227B0
    unsigned int GetSize() const { return m_uSize; }
    // match: 0x00D27040
    unsigned int GetCapacity() const { return m_uCapacity; }
    // match: 0x00BEDD60
    bool IsEmpty() const { return m_uSize == 0; }
    // match: 0x00D24380
    bool IsFull() const { return m_uSize == m_uCapacity; }
    ConstIterator GetBegin() const;
    Iterator GetBegin();
    ConstIterator GetEnd() const;
    Iterator GetEnd();
    // match: 0x011796E0
    const T *GetBack() const { return (m_uSize == 0) ? NULL : &m_pxData[m_uSize - 1]; }
    // match: 0x01179660
    T *GetBack() { return (m_uSize == 0) ? NULL : &m_pxData[m_uSize - 1]; }
    // match: 0x011797D0
    const T *GetFront() const { return (m_uSize == 0) ? NULL : m_pxData; }
    // match: 0x00C97EC0
    T *GetFront() { return (m_uSize == 0) ? NULL : m_pxData; }
    bool FindIndex(typename Asura_Collection_Vector_Param<T>::Type xTarget, unsigned int &uIndex) const;
    bool Contains(typename Asura_Collection_Vector_Param<T>::Type xTarget) const;
    // match: 0x00D227F0
    Iterator BeginIteration() { return GetBegin(); }
    // match: 0x00D22850
    ConstIterator BeginIteration() const { return GetBegin(); }
    SaveIterator BeginSaveIteration() const;

private:
    unsigned int m_uCapacity;
    unsigned int m_uSize;
    T *m_pxData;

    T *Allocate(const unsigned int uCapacity);
    void Deallocate(T *&pxDataArray);
    T *InsertIndexReturningData(const unsigned int uIndex, typename Asura_Collection_Vector_Param<T>::Type xData);
    static T *ElementConstructor(T *pxArray, const unsigned int uIndex, typename Asura_Collection_Vector_Param<T>::Type xData);
    static T *ElementDestructor(T *pxArray, const unsigned int uIndex);

















    // match: 0x00D23020
    T *GetPointerToBegin() { return m_pxData; }
    // match: 0x00D04420
    T *GetPointerToEnd() { return m_pxData + m_uSize; }
    // match: 0x00D243D0
    const T *GetPointerToBegin() const { return m_pxData; }
    // match: 0x0104AFB0
    const T *GetPointerToEnd() const { return m_pxData + m_uSize; }
};









// match: 0x00BEE340
template <class T>
inline Asura_Collection_Vector<T>::Asura_Collection_Vector(Asura_CollectionHelper_Allocation *pxAllocator)
    : Asura_Collection(pxAllocator), m_uCapacity(0u), m_uSize(0u), m_pxData(NULL)
{
}

















// match: 0x00D23CD0
template <class T>
inline Asura_Collection_Vector<T>::Asura_Collection_Vector(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator)
    : Asura_Collection(pxAllocator), m_uCapacity(0u), m_uSize(0u), m_pxData(NULL)
{
    Reserve(uCapacity);
}

// match: 0x00BEE220
template <class T>
inline Asura_Collection_Vector<T>::Asura_Collection_Vector(const Asura_Collection_Vector<T> &xOther)
    : Asura_Collection(xOther), m_uCapacity(0u), m_uSize(0u), m_pxData(NULL)
{
    Reserve(xOther.GetCapacity());
    for (ConstIterator xIterator = xOther.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {
        PushBack(xIterator.GetData());
    }
}

















// match: 0x00D23D60
template <class T>
inline Asura_Collection_Vector<T>::~Asura_Collection_Vector()
{
    Release();
}

// match: 0x00CDA690
template <class T>
inline Asura_Collection_Vector<T> &Asura_Collection_Vector<T>::operator=(const Asura_Collection_Vector<T> &xOther)
{
    if (this != &xOther)
    {
        Clear();
        Reserve(xOther.GetCapacity());
        for (ConstIterator xIterator = xOther.GetBegin(); xIterator.IsIterating(); xIterator.Next())
        {
            PushBack(xIterator.GetData());
        }
    }
    return *this;
}

// match: 0x00C89370
template <class T>
inline bool Asura_Collection_Vector<T>::operator==(const Asura_Collection_Vector<T> &xOther) const
{
    if (this != &xOther)
    {
        if (m_uSize != xOther.m_uSize)
        {
            return false;
        }

        for (unsigned int u = 0u; u < m_uSize; ++u)
        {
            if (m_pxData[u] == xOther.m_pxData[u])
            { // RULE-EXCEPTION: R17, +0x7D je and +0x7F jmp over the else are an empty block, PDB lines 349 and 352 leave its two braces, the size is exact only with it
            }
            else
            {
                return false;
            }
        }
    }

    return true;
}











// match: 0x00D23DC0
template <class T>
inline bool Asura_Collection_Vector<T>::Reserve(const unsigned int uCapacity)
{
    if (uCapacity > m_uCapacity) {
        T *pxNewData = Allocate(uCapacity);
        if (pxNewData == NULL) {
            return false;
        } else {
            for (unsigned int u = 0u; u < m_uSize; ++u) {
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

















// match: 0x00D255F0
template <class T>
inline void Asura_Collection_Vector<T>::Release()
{
    Clear();
    Deallocate(m_pxData);
    m_uCapacity = 0u;
}

// match: 0x00D240F0
template <class T>
inline typename Asura_Collection_Vector<T>::Iterator Asura_Collection_Vector<T>::GetBegin()
{
    return Asura_CollectionIterator_Factory<Iterator>::Create(*this, GetPointerToBegin());
}
// match: 0x00D03FE0
template <class T>
inline typename Asura_Collection_Vector<T>::Iterator Asura_Collection_Vector<T>::GetEnd()
{
    return Asura_CollectionIterator_Factory<Iterator>::Create(*this, GetPointerToEnd());
}
// match: 0x00D24080
template <class T>
inline typename Asura_Collection_Vector<T>::ConstIterator Asura_Collection_Vector<T>::GetBegin() const
{
    return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this, GetPointerToBegin());
}
// match: 0x012DD440
template <class T>
inline typename Asura_Collection_Vector<T>::ConstIterator Asura_Collection_Vector<T>::GetEnd() const
{
    return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this, GetPointerToEnd());
}

// match: 0x00BEFF20
template <class T>
inline typename Asura_Collection_Vector<T>::SaveIterator Asura_Collection_Vector<T>::BeginSaveIteration() const
{
    return Asura_CollectionIterator_Factory<SaveIterator>::Create(*this);
}

// match: 0x00BF10E0
template <class T>
inline T *Asura_Collection_Vector<T>::InsertIndexReturningData(const unsigned int uIndex, typename Asura_Collection_Vector_Param<T>::Type xData)
{






    if (m_uSize >= m_uCapacity) {
        ASURA_ASSERT(false, "Array size has reached capacity");
        return NULL;
    } else {
        if (uIndex <= m_uSize) {
            if (uIndex < m_uSize) {
                Asura_CollectionHelper_Algorithms::Shift<T *, T>(m_pxData, m_uCapacity, uIndex, m_uSize, 1);
            }
            ++m_uSize;
            return ElementConstructor(m_pxData, uIndex, xData);
        } else {











            ASURA_ASSERT(false, "Unexpected index for insertion.");
            return NULL;
        }
    }
}

// match: 0x00BF0480
template <class T>
inline bool Asura_Collection_Vector<T>::InsertIndex(const unsigned int uIndex, typename Asura_Collection_Vector_Param<T>::Type xData)
{
    T *pxElement = InsertIndexReturningData(uIndex, xData);
    return pxElement != NULL;
}































// match: 0x00D23EE0
template <class T>
inline bool Asura_Collection_Vector<T>::PushBack(typename Asura_Collection_Vector_Param<T>::Type xData)
{
    if (IsFull()) {
        ASURA_ASSERT(false, "Array size has reached capacity");
        return false;
    } else {
        const T *pxElement = ElementConstructor(m_pxData, m_uSize++, xData);
        return pxElement != NULL;
    }
}

// match: 0x00BEFEC0
template <class T>
inline bool Asura_Collection_Vector<T>::Insert(typename Asura_Collection_Vector_Param<T>::Type xData)
{
    return InsertIndex(m_uSize, xData);
}










template <typename T>
// match: 0x014BCD40
inline typename Asura_Collection_Vector<T>::Iterator Asura_Collection_Vector<T>::InsertReturningIterator(typename Asura_Collection_Vector_Param<T>::Type xData)
{

    return InsertIndexReturningIterator(m_uSize, xData);
}

template <typename T>
// match: 0x014BC920
inline typename Asura_Collection_Vector<T>::Iterator Asura_Collection_Vector<T>::Assign(const unsigned int uSize, typename Asura_Collection_Vector_Param<T>::Type xData)
{
    if (uSize > 0)
    {
        const unsigned int uNewSize = m_uSize + uSize;


        if (uNewSize <= m_uCapacity)
        {
            Iterator xFirstIterator = InsertReturningIterator(xData);


            for (unsigned int u = 1; u < uSize; ++u)
            {
                PushBack(xData);
            }
            return xFirstIterator;
        }
        else
        {
            ASURA_ASSERT(false, "Number of elements requested in Assign exceeds capacity of collection.");
            return Asura_CollectionIterator_Factory<Iterator>::CreateInvalid(*this);
        }
    }
    else
    {
        return Asura_CollectionIterator_Factory<Iterator>::CreateInvalid(*this);
    }
}




































































// match: 0x018837E0
template <class T>
inline bool Asura_Collection_Vector<T>::PopBack()
{
    if (m_uSize > 0) {

        const unsigned int uIndex = m_uSize - 1;

        return EraseIndex(uIndex);
    }
    else {

        return false;
    }
}
// match: 0x00D23FF0
template <class T>
inline void Asura_Collection_Vector<T>::Clear()
{

    for (unsigned int u = 0u; u < m_uSize; ++u) {

        ElementDestructor(m_pxData, u);
    }
    m_uSize = 0u;
}




// match: 0x01850A50
template <class T>
inline bool Asura_Collection_Vector<T>::FindIndex(typename Asura_Collection_Vector_Param<T>::Type xTarget, unsigned int &uIndex) const
{

    for (unsigned int u = 0u; u < m_uSize; ++u) {

        if (m_pxData[u] == xTarget) {

            uIndex = u;
            return true;
        }
    }
    return false;
}
// match: 0x012066A0
template <class T>
inline typename Asura_Collection_Vector<T>::Iterator Asura_Collection_Vector<T>::FindIterator(typename Asura_Collection_Vector_Param<T>::Type xTarget)
{
    unsigned int uIndex;
    T *pxData = FindIndex(xTarget, uIndex) ? &m_pxData[uIndex] : NULL;
    return Asura_CollectionIterator_Factory<Iterator>::Create(*this, pxData);
}




// match: 0x017F1470
template <class T>
inline typename Asura_Collection_Vector<T>::ConstIterator Asura_Collection_Vector<T>::FindIterator(typename Asura_Collection_Vector_Param<T>::Type xTarget) const
{
    unsigned int uIndex;
    T *pxData = FindIndex(xTarget, uIndex) ? &m_pxData[uIndex] : NULL;
    return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this, pxData);
}

// match: 0x01850940
template <class T>
inline bool Asura_Collection_Vector<T>::Contains(typename Asura_Collection_Vector_Param<T>::Type xTarget) const
{
    unsigned int uIndex;
    return FindIndex(xTarget, uIndex);
}





// match: 0x00D25660
template <class T>
inline T *Asura_Collection_Vector<T>::Allocate(const unsigned int uCapacity)
{
    T *pxDataArray;
    if (m_pxAllocator == NULL) {
        const unsigned int uNumBytes = uCapacity * sizeof(T);
        pxDataArray = reinterpret_cast<T *>(new (__FILE__, __LINE__, 0) unsigned char[uNumBytes]); // RULE-EXCEPTION: R4, raw byte buffer allocation for placement-new vector storage
    } else {
        m_pxAllocator->AllocateArray<T>(pxDataArray, uCapacity);
    }

    return pxDataArray;
}


// match: 0x00D25750
template <class T>
inline void Asura_Collection_Vector<T>::Deallocate(T *&pxDataArray)
{
    if (m_pxAllocator == NULL) {
        unsigned char *pucData = reinterpret_cast<unsigned char *>(pxDataArray); // RULE-EXCEPTION: R4, raw byte buffer deallocation for placement-new vector storage
        delete [] pucData;
    } else {
        m_pxAllocator->DeallocateArray<T>(pxDataArray);
    }
    pxDataArray = NULL;
}








// match: 0x00D257F0
template <class T>
inline T *Asura_Collection_Vector<T>::ElementConstructor(T *pxArray, const unsigned int uIndex, typename Asura_Collection_Vector_Param<T>::Type xData)
{
    T *pxData = &pxArray[uIndex];
    new (pxData) T(xData);
    return pxData;
}







// match: 0x00D258A0
template <class T>
inline T *Asura_Collection_Vector<T>::ElementDestructor(T *pxArray, const unsigned int uIndex)
{
    T *pxData = &pxArray[uIndex];
    pxData->~T();
    return pxData;
}








// match: 0x00D04560
template <class T>
inline typename Asura_Collection_Vector<T>::Iterator Asura_Collection_Vector<T>::InsertIndexReturningIterator(const unsigned int uIndex, typename Asura_Collection_Vector_Param<T>::Type xData)
{
    T *pxElement = InsertIndexReturningData(uIndex, xData);
    return Asura_CollectionIterator_Factory<Iterator>::Create(*this, pxElement);
}

// match: 0x00D03E50
template <class T>
inline bool Asura_Collection_Vector<T>::Insert(Iterator &xIterator, typename Asura_Collection_Vector_Param<T>::Type xData)
{
    const unsigned int xIndex = xIterator - GetBegin();
    xIterator = InsertIndexReturningIterator(xIndex, xData);
    return xIterator.IsValid();
}

// match: 0x00D045E0
template <class T>
inline bool Asura_Collection_Vector<T>::EraseIndex(const unsigned int uIndex)
{
    if (ElementDestructor(m_pxData, uIndex)) {
        Asura_CollectionHelper_Algorithms::Shift<T *, T>(m_pxData, m_uCapacity, uIndex + 1, m_uSize, -1);
        --m_uSize;
        return true;
    } else {
        return false;
    }
}

// match: 0x00D03EF0
template <class T>
inline bool Asura_Collection_Vector<T>::Erase(Iterator &xIterator)
{
    const T *pxData = xIterator.GetDataPointer();
    const int iIndex = static_cast<int>(pxData - m_pxData);
    if (IsIndexValid(iIndex)) {
        if (static_cast<unsigned int>(iIndex) == m_uSize - 1) {
            T *pxNext = NULL;
            xIterator = Asura_CollectionIterator_Factory<Iterator>::Create(*this, pxNext);
        }
        return EraseIndex(iIndex);
    } else {
        return false;
    }
}

// match: 0x00F9F170
template <class T>
inline bool Asura_Collection_Vector<T>::PushFront(typename Asura_Collection_Vector_Param<T>::Type xData)
{
    return InsertIndex(0u, xData);
}

// match: 0x00F9F1D0
template <class T>
inline bool Asura_Collection_Vector<T>::FindAndErase(typename Asura_Collection_Vector_Param<T>::Type xData)
{
    for (unsigned int u = 0u; u < m_uSize; u++) {
        if (m_pxData[u] == xData) {
            return EraseIndex(u);
        }
    }
    return false;
}

#ifdef ASURA_VECTOR_RESTORE_DEBUG_NEW
#undef ASURA_VECTOR_RESTORE_DEBUG_NEW
#include "Core/Asura_MemoryManagement_DebugOn.h"
#endif

namespace Asura_CollectionHelper_Serialisation {
namespace Implementation {
template <class T>
struct BeginReadingCollection<Asura_Collection_Vector<T> > {
    // match: 0x00BEF900
    bool operator()(Asura_Collection_Vector<T> &xCollection, const unsigned int uNumElements)
    {
        const unsigned int uCurrentSize = xCollection.GetSize();
        xCollection.Reserve(uCurrentSize + uNumElements);
        return true;
    }
};
}
}

// match: 0x00C34CB0
template <class T>
inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_Collection_Vector<T> &xVector)
{
    Asura_CollectionHelper_Serialisation::ReadFromChunkStream(xVector, xStream);
    return xStream;
}

// match: 0x00E00B80
template <class T>
inline bool Asura_Collection_Vector<T>::PopFront()
{
    return EraseIndex(0);
}
