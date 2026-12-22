#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Collection_Vector.h"
























































template <typename T1, typename T2, typename T3>
class Asura_Collection_SortedVector : public Asura_Collection {
public:
    typedef Asura_Collection_SortedVector<T1, T2, T3> THIS_CLASS;
    typedef Asura_Collection PARENT;
    typedef Asura_Collection_Vector<T2> MyCollection;
    typedef T1 KeyType;
    typedef T2 DataType;
    typedef T2 SerialisationDataType;
    typedef T3 CmpType;
    typedef Asura_CollectionTag_SortedData CategoryType;
    typedef typename MyCollection::Iterator Iterator;
    typedef typename MyCollection::ConstIterator ConstIterator;
    typedef typename MyCollection::SaveIterator SaveIterator;









    // match: 0x01048D30
    void Reserve(const unsigned int uCapacity) { m_xMyCollection.Reserve(uCapacity); }

    // match: 0x01048D90
    void Release() { m_xMyCollection.Release(); }



    Asura_Collection_SortedVector(Asura_CollectionHelper_Allocation *pxAllocator = 0);
    Asura_Collection_SortedVector(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator = 0);
    Asura_Collection_SortedVector(const Asura_Collection_SortedVector<T1, T2, T3> &xOther);
    Asura_Collection_SortedVector<T1, T2, T3> &operator=(const Asura_Collection_SortedVector<T1, T2, T3> &xOther);
    Iterator BeginIteration();
    ConstIterator BeginIteration() const;
    SaveIterator BeginSaveIteration() const;
    bool Insert(const T2 &xData);
    Iterator InsertReturningIterator(const T2 &xData);
    bool Insert(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData);
    bool Erase(Iterator &xIterator);
    bool Erase(typename Asura_Collection_Vector_Param<T1>::Type xKey);
    void Clear();
    Iterator FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey);
    ConstIterator FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey) const;
    bool Contains(typename Asura_Collection_Vector_Param<T1>::Type xKey) const;
    const T2 *GetBack() const;
    const T2 *GetFront() const;
    Iterator InsertReturningIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData);
    bool FindIndex(typename Asura_Collection_Vector_Param<T1>::Type xKey, unsigned int &uIndex) const;
    bool IsIndexValid(const unsigned int uIndex) const;









    // match: 0x01290250
    T2 *GetBack() { return m_xMyCollection.GetBack(); }


    // match: 0x012902B0
    T2 *GetFront() { return m_xMyCollection.GetFront(); }


    // match: 0x00CADB00
    T2 &operator[](const unsigned int uIndex) { return m_xMyCollection[uIndex]; }

    const T2 &operator[](const unsigned int uIndex) const { return m_xMyCollection[uIndex]; }


















    // match: 0x017A7970
    unsigned int GetSize() const { return m_xMyCollection.GetSize(); }
    // match: 0x01048DF0
    unsigned int GetCapacity() const { return m_xMyCollection.GetCapacity(); }
    // match: 0x012903D0
    bool IsEmpty() const { return m_xMyCollection.IsEmpty(); }
    // match: 0x010F2C70
    bool IsFull() const { return m_xMyCollection.IsFull(); }






    // match: 0x00D01930
    Iterator GetBegin() { return m_xMyCollection.GetBegin(); }
    // match: 0x00D03870
    Iterator GetEnd() { return m_xMyCollection.GetEnd(); }
    // match: 0x0104A5D0
    ConstIterator GetBegin() const { return m_xMyCollection.GetBegin(); }
    // match: 0x0104A630
    ConstIterator GetEnd() const { return m_xMyCollection.GetEnd(); }

private:
    /* 0x0004 */ MyCollection m_xMyCollection;
};








// match: 0x0104C9E0
template <typename T1, typename T2, typename T3>
Asura_Collection_SortedVector<T1, T2, T3>::Asura_Collection_SortedVector(Asura_CollectionHelper_Allocation *pxAllocator) : PARENT(NULL), m_xMyCollection(pxAllocator)
{
}



// match: 0x00D05B10
template <typename T1, typename T2, typename T3>
Asura_Collection_SortedVector<T1, T2, T3>::Asura_Collection_SortedVector(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator) : PARENT(NULL), m_xMyCollection(uCapacity, pxAllocator)
{
}


// match: 0x012A06E0
template <typename T1, typename T2, typename T3>
Asura_Collection_SortedVector<T1, T2, T3>::Asura_Collection_SortedVector(const Asura_Collection_SortedVector<T1, T2, T3> &xOther) : PARENT(xOther), m_xMyCollection(xOther.m_xMyCollection)
{
}



// match: 0x00F30F80
template <typename T1, typename T2, typename T3>
Asura_Collection_SortedVector<T1, T2, T3> &Asura_Collection_SortedVector<T1, T2, T3>::operator=(const Asura_Collection_SortedVector<T1, T2, T3> &xOther)
{

    if (this != &xOther) {

        PARENT::operator=(xOther);
        m_xMyCollection = xOther.m_xMyCollection;
    }
    return *this;
}



// match: 0x0104A340
template <typename T1, typename T2, typename T3>
typename Asura_Collection_SortedVector<T1, T2, T3>::Iterator Asura_Collection_SortedVector<T1, T2, T3>::BeginIteration()
{
    return m_xMyCollection.BeginIteration();
}
// match: 0x0104A2E0
template <typename T1, typename T2, typename T3>
typename Asura_Collection_SortedVector<T1, T2, T3>::ConstIterator Asura_Collection_SortedVector<T1, T2, T3>::BeginIteration() const
{
    return m_xMyCollection.BeginIteration();
}
// match: 0x00E88FF0
template <typename T1, typename T2, typename T3>
typename Asura_Collection_SortedVector<T1, T2, T3>::SaveIterator Asura_Collection_SortedVector<T1, T2, T3>::BeginSaveIteration() const
{
    return m_xMyCollection.BeginSaveIteration();
}



// match: 0x00D910B0
template <typename T1, typename T2, typename T3>
bool Asura_Collection_SortedVector<T1, T2, T3>::Insert(const T2 &xData)
{
    Iterator xLocation = Asura_CollectionHelper_Algorithms::LowerBound(GetBegin(), GetEnd(), xData, T3());

    return m_xMyCollection.Insert(xLocation, xData);
}
// match: 0x017B9400
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
template <typename T1, typename T2, typename T3>
typename Asura_Collection_SortedVector<T1, T2, T3>::Iterator Asura_Collection_SortedVector<T1, T2, T3>::InsertReturningIterator(const T2 &xData) {
    Iterator xLocation = Asura_CollectionHelper_Algorithms::LowerBound(GetBegin(), GetEnd(), xData, T3());

    m_xMyCollection.Insert(xLocation, xData);
    return xLocation;
}

// match: 0x00D90DF0
template <typename T1, typename T2, typename T3>
bool Asura_Collection_SortedVector<T1, T2, T3>::Insert(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData)
{
    Iterator xLocation = Asura_CollectionHelper_Algorithms::LowerBound(GetBegin(), GetEnd(), xKey, T3());

    return m_xMyCollection.Insert(xLocation, xData);
}












// match: 0x00D03690
template <typename T1, typename T2, typename T3>
bool Asura_Collection_SortedVector<T1, T2, T3>::Erase(Iterator &xIterator)
{
    return m_xMyCollection.Erase(xIterator);
}
// match: 0x00E26B80
template <typename T1, typename T2, typename T3>
bool Asura_Collection_SortedVector<T1, T2, T3>::Erase(typename Asura_Collection_Vector_Param<T1>::Type xKey)
{
    Iterator xIterator = FindIterator(xKey);

    return m_xMyCollection.Erase(xIterator);
}
// match: 0x00D025E0
template <typename T1, typename T2, typename T3>
void Asura_Collection_SortedVector<T1, T2, T3>::Clear()
{
    m_xMyCollection.Clear();
}




















// match: 0x0104A250
template <typename T1, typename T2, typename T3>
typename Asura_Collection_SortedVector<T1, T2, T3>::Iterator Asura_Collection_SortedVector<T1, T2, T3>::FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey)
{
    return Asura_CollectionHelper_Algorithms::BinarySearch(GetBegin(), GetEnd(), xKey, T3());
}
// match: 0x0104A1C0
template <typename T1, typename T2, typename T3>
typename Asura_Collection_SortedVector<T1, T2, T3>::ConstIterator Asura_Collection_SortedVector<T1, T2, T3>::FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey) const
{
    return Asura_CollectionHelper_Algorithms::BinarySearch(GetBegin(), GetEnd(), xKey, T3());
}
// match: 0x0104AC00
template <typename T1, typename T2, typename T3>
bool Asura_Collection_SortedVector<T1, T2, T3>::Contains(typename Asura_Collection_Vector_Param<T1>::Type xKey) const
{
    ConstIterator xIterator = FindIterator(xKey);

    return xIterator.IsIterating();
}













namespace Asura_CollectionHelper_Serialisation {
namespace Implementation {
template <class CollectionType> struct BeginReadingCollection;

template <class T1, class T2, class T3>
struct BeginReadingCollection<Asura_Collection_SortedVector<T1, T2, T3> > {
    // match: 0x00F31E20
    bool operator()(Asura_Collection_SortedVector<T1, T2, T3> &xCollection, const unsigned int uNumElements)
    {
        const unsigned int uCurrentSize = xCollection.GetSize();


        xCollection.Reserve(uCurrentSize + uNumElements);
        return true;
    }
};
}
}
