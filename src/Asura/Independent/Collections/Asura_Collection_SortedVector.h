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
    Asura_Collection_SortedVector(Asura_CollectionHelper_Allocation *pxAllocator = 0) : Asura_Collection(NULL), m_xMyCollection(pxAllocator) {}
    // match: 0x00D05B10
    Asura_Collection_SortedVector(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator = 0) : Asura_Collection(NULL), m_xMyCollection(uCapacity, pxAllocator) {}
    Asura_Collection_SortedVector<T1, T2, T3> &operator=(const Asura_Collection_SortedVector<T1, T2, T3> &);
    void Release();
    // match: 0x00D035B0
    // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
    bool Insert(const T2 &xData)
    {
        Iterator xLocation = Asura_CollectionHelper_Algorithms::LowerBound(GetBegin(), GetEnd(), xData, T3());
        return m_xMyCollection.Insert(xLocation, xData);
    }
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > InsertReturningIterator(const T2 &);
    // match: 0x00D025E0
    void Clear() { m_xMyCollection.Clear(); }
    // match: 0x00D03690
    bool Erase(Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > &xIterator) { return m_xMyCollection.Erase(xIterator); }
    T2 *GetBack();
    const T2 *GetBack() const;
    T2 *GetFront();
    const T2 *GetFront() const;
    bool IsEmpty() const;
    // match: 0x010F2C70
    bool IsFull() const { return m_xMyCollection.IsFull(); }
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > BeginIteration();
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > BeginIteration() const;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > BeginSaveIteration() const;
    // match: 0x00D01930
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > GetBegin() { return m_xMyCollection.GetBegin(); }
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > GetBegin() const;
    // match: 0x00D03870
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > GetEnd() { return m_xMyCollection.GetEnd(); }
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > GetEnd() const;
private:
    /* 0x0004 */ Asura_Collection_Vector<T2> m_xMyCollection;
    // pdbx: omitted 16 method(s) with varying/trait-dependent signatures
};
