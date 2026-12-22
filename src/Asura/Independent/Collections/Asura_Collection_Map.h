#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Collection_SortedVector.h"
#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Collections/Asura_Pair.h"
#include "Core/Asura_GeneralPurposeFunctors.h"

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
    // match: 0x0104C970
    Asura_Collection_MultiMap(Asura_CollectionHelper_Allocation *pxAllocator = 0) : Asura_Collection(NULL), m_xMyCollection(pxAllocator) {}
    // match: 0x00D05AA0
    Asura_Collection_MultiMap(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator = 0) : Asura_Collection(NULL), m_xMyCollection(uCapacity, pxAllocator) {}
    Asura_Collection_MultiMap(const Asura_Collection_MultiMap<T1, T2> &);
    Asura_Collection_MultiMap<T1, T2> &operator=(const Asura_Collection_MultiMap<T1, T2> &);
    void Reserve(const unsigned int uCapacity) { m_xMyCollection.Reserve(uCapacity); }
    void Release() { m_xMyCollection.Release(); }
    // match: 0x00D02640
    bool Insert(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData)
    {
        Asura_Pair<T1, T2> xPair(xKey, xData);
        return m_xMyCollection.Insert(xPair);
    }
    bool Insert(const Asura_Pair<T1, T2> &);
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> InsertReturningIterator(const Asura_Pair<T1, T2> &);
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> InsertReturningIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData)
    {
        Asura_Pair<T1, T2> xPair(xKey, xData);
        MyIterator xIterator = m_xMyCollection.InsertReturningIterator(xPair);
        return Iterator(xIterator);
    }
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey)
    {
        MyIterator xIterator = m_xMyCollection.FindIterator(xKey);
        return Iterator(xIterator);
    }
    Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey) const
    {
        MyConstIterator xIterator = m_xMyCollection.FindIterator(xKey);
        return ConstIterator(xIterator);
    }
    bool Contains(typename Asura_Collection_Vector_Param<T1>::Type xKey) const { return m_xMyCollection.Contains(xKey); }
    // match: 0x00D00EC0
    void Clear() { m_xMyCollection.Clear(); }
    // match: 0x00D02700
    bool Erase(Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> &xIterator) { return m_xMyCollection.Erase(xIterator); }
    T2 *GetBack(); bool Erase(typename Asura_Collection_Vector_Param<T1>::Type xKey);
    const T2 *GetBack() const;
    T2 *GetFront();
    const T2 *GetFront() const;
    unsigned int GetSize() const { return m_xMyCollection.GetSize(); }
    unsigned int GetCapacity() const { return m_xMyCollection.GetCapacity(); }
    bool IsEmpty() const { return m_xMyCollection.IsEmpty(); }
    bool IsFull() const { return m_xMyCollection.IsFull(); }
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> BeginIteration()
    {
        MyIterator xIterator = m_xMyCollection.BeginIteration();
        return Iterator(xIterator);
    }
    Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> BeginIteration() const
    {
        MyConstIterator xIterator = m_xMyCollection.BeginIteration();
        return ConstIterator(xIterator);
    }
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > > BeginSaveIteration() const;
    // match: 0x00D00F20
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> GetBegin()
    {
        Iterator xIterator(m_xMyCollection.GetBegin());
        return xIterator;
    }
    Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> GetBegin() const;
    // match: 0x017B87B0
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> GetEnd()
    {
        Iterator xIterator(m_xMyCollection.GetEnd());
        return xIterator;
    }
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
    Asura_Collection_Map(Asura_CollectionHelper_Allocation *pxAllocator = NULL) : Asura_Collection(NULL), m_xMyCollection(pxAllocator) {}
    Asura_Collection_Map(const unsigned int uCapacity, Asura_CollectionHelper_Allocation *pxAllocator = NULL) : Asura_Collection(NULL), m_xMyCollection(uCapacity, pxAllocator) {}
    Asura_Collection_Map(const Asura_Collection_Map<T1, T2> &);
    Asura_Collection_Map<T1, T2> &operator=(const Asura_Collection_Map<T1, T2> &);
    void Reserve(const unsigned int uCapacity) { m_xMyCollection.Reserve(uCapacity); }
    void Release() { m_xMyCollection.Release(); }
    bool Insert(const Asura_Pair<T1, T2> &);
    bool Insert(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData)
    {
        if (m_xMyCollection.Contains(xKey)) {
            return false;
        } else {
            return m_xMyCollection.Insert(xKey, xData);
        }
    }
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> InsertReturningIterator(const Asura_Pair<T1, T2> &);
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> InsertReturningIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey, typename Asura_Collection_Vector_Param<T2>::Type xData)
    {
        if (m_xMyCollection.Contains(xKey)) {
            return m_xMyCollection.GetEnd();
        } else {
            return m_xMyCollection.InsertReturningIterator(xKey, xData);
        }
    }
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey) { return m_xMyCollection.FindIterator(xKey); }
    Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> FindIterator(typename Asura_Collection_Vector_Param<T1>::Type xKey) const { return m_xMyCollection.FindIterator(xKey); }
    bool Contains(typename Asura_Collection_Vector_Param<T1>::Type xKey) const { return m_xMyCollection.Contains(xKey); }
    void Clear() { m_xMyCollection.Clear(); }
    bool Erase(Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> &xIterator) { return m_xMyCollection.Erase(xIterator); }
    T2 *GetBack(); bool Erase(typename Asura_Collection_Vector_Param<T1>::Type xKey);
    const T2 *GetBack() const;
    T2 *GetFront();
    const T2 *GetFront() const;
    unsigned int GetSize() const { return m_xMyCollection.GetSize(); }
    unsigned int GetCapacity() const { return m_xMyCollection.GetCapacity(); }
    bool IsEmpty() const { return m_xMyCollection.IsEmpty(); }
    bool IsFull() const { return m_xMyCollection.IsFull(); }
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> BeginIteration() { return m_xMyCollection.BeginIteration(); }
    // match: 0x01048350
    Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> BeginIteration() const { return m_xMyCollection.BeginIteration(); }
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > > BeginSaveIteration() const;
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> GetBegin() { return m_xMyCollection.GetBegin(); }
    Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, const T2> GetBegin() const;
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<T1, T2> > >, T2> GetEnd() { return m_xMyCollection.GetEnd(); }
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
    bool operator()(const T1 &xLhs, const T2 &xRhs) const { return m_xCmp(m_xReadKey(xLhs), xRhs); }
    bool operator()(const T2 &xLhs, const T1 &xRhs) const { return m_xCmp(xLhs, m_xReadKey(xRhs)); }
private:
    /* 0x0000 */ T4 m_xCmp;
    /* 0x0001 */ T3 m_xReadKey;
};
// match: 0x00E24340
template <typename T1, typename T2>
inline bool Asura_Collection_Map<T1, T2>::Erase(typename Asura_Collection_Vector_Param<T1>::Type xKey) { return m_xMyCollection.Erase(xKey); }
// match: 0x00E26080
template <typename T1, typename T2>
inline bool Asura_Collection_MultiMap<T1, T2>::Erase(typename Asura_Collection_Vector_Param<T1>::Type xKey) { return m_xMyCollection.Erase(xKey); }


































































































































































































































































































































































































































































namespace Asura_CollectionHelper_Serialisation {
namespace Implementation {
template <typename T1, typename T2> struct BeginReadingCollection<Asura_Collection_Map<T1, T2> > {
    // match: 0x012B6C40
    bool operator()(Asura_Collection_Map<T1, T2> &xCollection, const unsigned int uNumElements)
    {
        const unsigned int uCurrentSize = xCollection.GetSize();


        xCollection.Reserve(uCurrentSize + uNumElements);
        return true;
    }
};




template <typename T1, typename T2>
struct BeginReadingCollection<Asura_Collection_MultiMap<T1, T2> > {
    // match: 0x012B6AB0
    bool operator()(Asura_Collection_MultiMap<T1, T2> &xCollection, const unsigned int uNumElements)
    {
        const unsigned int uCurrentSize = xCollection.GetSize();


        xCollection.Reserve(uCurrentSize + uNumElements);
        return true;
    }
};
}
}
