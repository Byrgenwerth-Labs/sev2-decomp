#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Collection_SortedVector.h"
#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Collections/Asura_Pair.h"

class Asura_CollectionHelper_Allocation;
struct Asura_CollectionTag_SortedKeyData;
template <typename T> class Asura_Collection_Vector;
template <typename T> class Asura_ConstIterator_RandomAccess;
namespace Asura_GeneralPurposeFunctors { template <typename T> struct LessThan; }
template <typename T1, typename T2> class Asura_IteratorAdapter_KeyDataPair;
template <typename T> class Asura_Iterator_RandomAccess;
template <typename T1, typename T2, typename T3, typename T4> class Asura_Map_CompareKey;
template <typename T1, typename T2> struct Asura_Pair_ReadFirst;

// pdbx: class template (9 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2>
class Asura_Collection_MultiMap : public Asura_Collection {
public:
    typedef Asura_Collection PARENT;
    typedef Asura_Pair<T1, T2> KeyDataPair;
    typedef Asura_Collection_SortedVector<T1, Asura_Pair<T1, T2>, Asura_Map_CompareKey<Asura_Pair<T1, T2>, T1, Asura_Pair_ReadFirst<Asura_Pair<T1, T2>, T1>, Asura_GeneralPurposeFunctors::LessThan<T1> > > MyCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > > MyIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > > MyConstIterator;
    typedef T1 KeyType;
    typedef T2 DataType;
    typedef Asura_Pair<T1, T2> SerialisationDataType;
    typedef Asura_Map_CompareKey<Asura_Pair<T1, T2>, T1, Asura_Pair_ReadFirst<Asura_Pair<T1, T2>, T1>, Asura_GeneralPurposeFunctors::LessThan<T1> > CmpType;
    typedef Asura_CollectionTag_SortedKeyData CategoryType;
    typedef Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> Iterator;
    typedef Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> ConstIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > > SaveIterator;
    Asura_Collection_MultiMap(Asura_CollectionHelper_Allocation *pxAllocator = 0) : Asura_Collection(NULL), m_xMyCollection(pxAllocator) {}
    // match: 0x00D05AA0
    Asura_Collection_MultiMap(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator = 0) : Asura_Collection(NULL), m_xMyCollection(uCapacity, pxAllocator) {}
    Asura_Collection_MultiMap(const Asura_Collection_MultiMap<T1, T2> &);
    Asura_Collection_MultiMap<T1, T2> &operator=(const Asura_Collection_MultiMap<T1, T2> &);
    void Release();
    // match: 0x00D02640
    bool Insert(const T1 xKey, const T2 &xData)
    {
        Asura_Pair<T1, T2> xPair(xKey, xData);
        return m_xMyCollection.Insert(xPair);
    }
    bool Insert(const Asura_Pair<T1, T2> &);
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> InsertReturningIterator(const Asura_Pair<T1, T2> &);
    // match: 0x00D00EC0
    void Clear() { m_xMyCollection.Clear(); }
    // match: 0x00D02700
    bool Erase(Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> &xIterator) { return m_xMyCollection.Erase(xIterator); }
    T2 *GetBack();
    const T2 *GetBack() const;
    T2 *GetFront();
    const T2 *GetFront() const;
    bool IsEmpty() const;
    bool IsFull() const;
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> BeginIteration();
    Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> BeginIteration() const;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > > BeginSaveIteration() const;
    // match: 0x00D00F20
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> GetBegin()
    {
        Iterator xIterator(m_xMyCollection.GetBegin());
        return xIterator;
    }
    Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> GetBegin() const;
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> GetEnd();
    Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> GetEnd() const;
protected:
    /* 0x0004 */ Asura_Collection_SortedVector<T1, Asura_Pair<T1, T2>, Asura_Map_CompareKey<Asura_Pair<T1, T2>, T1, Asura_Pair_ReadFirst<Asura_Pair<T1, T2>, T1>, Asura_GeneralPurposeFunctors::LessThan<T1> > > m_xMyCollection;
    // pdbx: omitted 10 method(s) with varying/trait-dependent signatures
};

// pdbx: class template (7 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2>
class Asura_Collection_Map : public Asura_Collection {
public:
    typedef Asura_Collection PARENT;
    typedef Asura_Collection_MultiMap<T1, T2> MyCollection;
    typedef T1 KeyType;
    typedef T2 DataType;
    typedef Asura_Pair<T1, T2> SerialisationDataType;
    typedef Asura_Map_CompareKey<Asura_Pair<T1, T2>, T1, Asura_Pair_ReadFirst<Asura_Pair<T1, T2>, T1>, Asura_GeneralPurposeFunctors::LessThan<T1> > CmpType;
    typedef Asura_CollectionTag_SortedKeyData CategoryType;
    typedef Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> Iterator;
    typedef Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> ConstIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > > SaveIterator;
    Asura_Collection_Map(Asura_CollectionHelper_Allocation * = NULL);
    Asura_Collection_Map(const unsigned int, Asura_CollectionHelper_Allocation * = NULL);
    Asura_Collection_Map(const Asura_Collection_Map<T1, T2> &);
    Asura_Collection_Map<T1, T2> &operator=(const Asura_Collection_Map<T1, T2> &);
    void Reserve(const unsigned int);
    void Release();
    bool Insert(const Asura_Pair<T1, T2> &);
    bool Insert(typename Asura_Collection_Vector_Param<T1>::Type, const T2 &);
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> InsertReturningIterator(const Asura_Pair<T1, T2> &);
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> InsertReturningIterator(const T1, const T2);
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> FindIterator(typename Asura_Collection_Vector_Param<T1>::Type);
    bool Contains(const T1) const;
    void Clear();
    bool Erase(Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> &);
    T2 *GetBack();
    const T2 *GetBack() const;
    T2 *GetFront();
    const T2 *GetFront() const;
    unsigned int GetSize() const;
    unsigned int GetCapacity() const;
    bool IsEmpty() const;
    bool IsFull() const;
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> BeginIteration();
    Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> BeginIteration() const;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > > BeginSaveIteration() const;
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> GetBegin();
    Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> GetBegin() const;
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> GetEnd();
    Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> GetEnd() const;
protected:
    /* 0x0004 */ Asura_Collection_MultiMap<T1, T2> m_xMyCollection;
    // pdbx: omitted 6 method(s) with varying/trait-dependent signatures
};

// pdbx: class template (9 instances in PDB)
template <typename T1, typename T2, typename T3, typename T4>
class Asura_Map_CompareKey {
public:
    // match: 0x00D049E0
    bool operator()(const T1 &xLhs, const T1 &xRhs) const { return m_xCmp(m_xReadKey(xLhs), m_xReadKey(xRhs)); }
    bool operator()(const T1 &, const T2 &) const;
    bool operator()(const T2 &, const T1 &) const;
private:
    /* 0x0000 */ T4 m_xCmp;
    /* 0x0001 */ T3 m_xReadKey;
};
