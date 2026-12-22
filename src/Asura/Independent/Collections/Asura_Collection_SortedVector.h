#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Collection_Vector.h"

struct Asura_CollectionTag_SortedData;
template <typename T> class Asura_ConstIterator_RandomAccess;
template <typename T> class Asura_Iterator_RandomAccess;

// pdbx: class template (15 instances in PDB); trait-varying methods omitted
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
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > Iterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > ConstIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > SaveIterator;
    // match: 0x0104C9E0
    Asura_Collection_SortedVector(Asura_CollectionHelper_Allocation *pxAllocator = 0) : Asura_Collection(NULL), m_xMyCollection(pxAllocator) {}
    // match: 0x00D05B10
    Asura_Collection_SortedVector(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator = 0) : Asura_Collection(NULL), m_xMyCollection(uCapacity, pxAllocator) {}
    Asura_Collection_SortedVector<T1, T2, T3> &operator=(const Asura_Collection_SortedVector<T1, T2, T3> &);
    // match: 0x01048D30
    void Reserve(const unsigned int uCapacity) { m_xMyCollection.Reserve(uCapacity); }
    // match: 0x01048D90
    void Release() { m_xMyCollection.Release(); }
    // match: 0x00D910B0
    bool Insert(const T2 &xData)
    {
        Iterator xLocation = Asura_CollectionHelper_Algorithms::LowerBound(GetBegin(), GetEnd(), xData, T3());
        return m_xMyCollection.Insert(xLocation, xData);
    }
    // match: 0x017B9400
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > InsertReturningIterator(const T2 &xData)
    {
        Iterator xLocation = Asura_CollectionHelper_Algorithms::LowerBound(GetBegin(), GetEnd(), xData, T3());
        m_xMyCollection.Insert(xLocation, xData);
        return xLocation;
    }
    // match: 0x0104A250
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey)
    {
        return Asura_CollectionHelper_Algorithms::BinarySearch(GetBegin(), GetEnd(), xKey, T3());
    }
    // match: 0x0104A1C0
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey) const
    {
        return Asura_CollectionHelper_Algorithms::BinarySearch(GetBegin(), GetEnd(), xKey, T3());
    }
    // match: 0x0104AC00
    bool Contains(typename Asura_Collection_Vector_Param<T1>::Type xKey) const
    {
        ConstIterator xIterator = FindIterator(xKey);
        return xIterator.IsIterating();
    }
    // match: 0x00D025E0
    void Clear() { m_xMyCollection.Clear(); }
    // match: 0x00D03690
    bool Erase(Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > &xIterator) { return m_xMyCollection.Erase(xIterator); }
    // match: 0x00CADB00
    T2 &operator[](const unsigned int uIndex) { return m_xMyCollection[uIndex]; }
    const T2 &operator[](const unsigned int uIndex) const { return m_xMyCollection[uIndex]; }
    T2 *GetBack(); bool Erase(typename Asura_Collection_Vector_Param<T1>::Type xKey);
    const T2 *GetBack() const;
    T2 *GetFront(); bool Insert(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData);
    const T2 *GetFront() const;
    // match: 0x017A7970
    unsigned int GetSize() const { return m_xMyCollection.GetSize(); }
    // match: 0x01048DF0
    unsigned int GetCapacity() const { return m_xMyCollection.GetCapacity(); }
    bool IsEmpty() const { return m_xMyCollection.IsEmpty(); }
    // match: 0x010F2C70
    bool IsFull() const { return m_xMyCollection.IsFull(); }
    // match: 0x0104A340
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > BeginIteration() { return m_xMyCollection.BeginIteration(); }
    // match: 0x0104A2E0
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > BeginIteration() const { return m_xMyCollection.BeginIteration(); }
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > BeginSaveIteration() const;
    // match: 0x00D01930
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > GetBegin() { return m_xMyCollection.GetBegin(); }
    // match: 0x0104A5D0
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > GetBegin() const { return m_xMyCollection.GetBegin(); }
    // match: 0x00D03870
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > GetEnd() { return m_xMyCollection.GetEnd(); }
    // match: 0x0104A630
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > GetEnd() const { return m_xMyCollection.GetEnd(); }
private:
    /* 0x0004 */ Asura_Collection_Vector<T2> m_xMyCollection;
    // pdbx: omitted 16 method(s) with varying/trait-dependent signatures
};
// match: 0x00E26B80
template <typename T1, typename T2, typename T3>
inline bool Asura_Collection_SortedVector<T1, T2, T3>::Erase(typename Asura_Collection_Vector_Param<T1>::Type xKey)
{
    Iterator xIterator = FindIterator(xKey);

    return m_xMyCollection.Erase(xIterator);
}
// match: 0x00D90DF0
template <typename T1, typename T2, typename T3>
inline bool Asura_Collection_SortedVector<T1, T2, T3>::Insert(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData)
{
    Iterator xLocation = Asura_CollectionHelper_Algorithms::LowerBound(GetBegin(), GetEnd(), xKey, T3());
    return m_xMyCollection.Insert(xLocation, xData);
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
