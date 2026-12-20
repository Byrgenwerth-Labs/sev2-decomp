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
    Asura_Collection_SortedVector<T1, T2, T3> &operator=(const Asura_Collection_SortedVector<T1, T2, T3> &);
    void Release();
    bool Insert(const T2 &);
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > InsertReturningIterator(const T2 &);
    void Clear();
    bool Erase(Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > &);
    T2 *GetBack();
    const T2 *GetBack() const;
    T2 *GetFront();
    const T2 *GetFront() const;
    bool IsEmpty() const;
    bool IsFull() const;
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > BeginIteration();
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > BeginIteration() const;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > BeginSaveIteration() const;
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > GetBegin();
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > GetBegin() const;
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<T2> > GetEnd();
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<T2> > GetEnd() const;
private:
    /* 0x0004 */ Asura_Collection_Vector<T2> m_xMyCollection;
    // pdbx: omitted 16 method(s) with varying/trait-dependent signatures
};
