#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Iterator_HashTable.h"

struct Asura_CollectionTag_UnsortedKeyData;
template <typename T1, typename T2> class Asura_Pair;

// pdbx: class template (43 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2>
class Asura_CollectionNode_HashTable {
public:
    typedef T1 KeyType;
    typedef T2 DataType;
    typedef Asura_Pair<T1, T2> KeyDataPair;
    typedef Asura_CollectionNode_HashTable<T1, T2> Node;
private:
    Asura_CollectionNode_HashTable();
    Asura_CollectionNode_HashTable(const Asura_CollectionNode_HashTable<T1, T2> &);
public:
    const T1 &GetKey() const;
    void GetKey(T1 &) const;
    T2 &GetData();
    const T2 &GetData() const;
    void GetData(T2 *&);
    void GetData(const T2 *&) const;
    void GetData(Asura_Pair<T1, T2> *&);
    void GetData(const Asura_Pair<T1, T2> *&) const;
    Asura_CollectionNode_HashTable<T1, T2> *&GetNext();
    Asura_CollectionNode_HashTable<T1, T2> *GetNext() const;
    void SetNext(Asura_CollectionNode_HashTable<T1, T2> *);
private:
    /* 0x0000 */ Asura_CollectionNode_HashTable<T1, T2> *m_pxNext;
    /* 0x0004 */ Asura_Pair<T1, T2> m_xKeyDataPair;
    Asura_CollectionNode_HashTable<T1, T2> &operator=(const Asura_CollectionNode_HashTable<T1, T2> &);
    // pdbx: omitted 3 method(s) with varying/trait-dependent signatures
};

// pdbx: class template (43 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2, typename T3>
class Asura_Collection_HashTable : public Asura_Collection {
public:
    typedef Asura_Collection_HashTable<T1, T2, T3> THIS_CLASS;
    typedef Asura_CollectionNode_HashTable<T1, T2> Node;
    typedef T1 KeyType;
    typedef T2 DataType;
    typedef T3 HashType;
    typedef Asura_Pair<T1, T2> SerialisationDataType;
    typedef Asura_CollectionTag_UnsortedKeyData CategoryType;
    typedef Asura_Iterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> > Iterator;
    typedef Asura_ConstIterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> > ConstIterator;
    typedef Asura_ConstIterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, Asura_Pair<T1, T2>, Asura_CollectionNode_HashTable<T1, T2> > SaveIterator;
    Asura_Collection_HashTable(const Asura_Collection_HashTable<T1, T2, T3> &);
    Asura_Collection_HashTable(const unsigned int, Asura_CollectionHelper_Allocation * = 0);
    Asura_Collection_HashTable(Asura_CollectionHelper_Allocation * = 0);
    ~Asura_Collection_HashTable();
    Asura_Collection_HashTable<T1, T2, T3> &operator=(const Asura_Collection_HashTable<T1, T2, T3> &);
    void SetNumBuckets(const unsigned int);
    bool Insert(const T1, typename Asura_Collection_Param<T2>::Type);
    bool Insert(const Asura_Pair<T1, T2> &);
    Asura_Iterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> > InsertReturningIterator(const Asura_Pair<T1, T2> &);
    void Clear();
    void Release();
    bool Erase(Asura_Iterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> > &);
    bool Erase(const T1);
    T2 *Find(const T1) const;
    Asura_ConstIterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> > FindIterator(const T1) const;
    Asura_Iterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> > FindIterator(const T1);
    bool Contains(const T1) const;
    unsigned int GetSize() const;
    bool IsEmpty() const;
    Asura_Iterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> > GetBegin();
    Asura_ConstIterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> > GetBegin() const;
    Asura_Iterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> > GetEnd();
    Asura_ConstIterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> > GetEnd() const;
    Asura_Iterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> > BeginIteration();
    Asura_ConstIterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> > BeginIteration() const;
    Asura_ConstIterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, Asura_Pair<T1, T2>, Asura_CollectionNode_HashTable<T1, T2> > BeginSaveIteration() const;
    typedef Asura_Collection PARENT;
private:
    /* 0x0004 */ Asura_CollectionNode_HashTable<T1, T2> **m_ppBucketArray;
    /* 0x0008 */ unsigned int m_uBucketsSize;
    /* 0x000C */ unsigned int m_uLN2BucketsSize;
    /* 0x0010 */ int m_iNumberOfNodes;
    void DeallocateNode(Asura_CollectionNode_HashTable<T1, T2> *);
    void AllocateBuckets();
    void DeallocateBuckets();
    // pdbx: omitted 14 method(s) with varying/trait-dependent signatures
};

// pdbx: class template (6 instances in PDB); trait-varying methods omitted
template <typename T>
struct Asura_Default_Hash {
    // pdbx: omitted 1 method(s) with varying/trait-dependent signatures
};
