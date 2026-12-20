#pragma once

struct Asura_IteratorTag_Forward;

// pdbx: class template (53 instances in PDB)
namespace Asura_CollectionHelper_Algorithms { namespace Implementation {
template <typename T>
class HashTable_InitialData {
public:
    HashTable_InitialData(const unsigned int, T *);
private:
    HashTable_InitialData();
    HashTable_InitialData(const Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<T> &);
public:
    unsigned int GetBucket() const;
    T *GetNode() const;
private:
    /* 0x0000 */ unsigned int m_uBucket;
    /* 0x0004 */ T *m_pxNode;
    Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<T> &operator=(const Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<T> &);
};
} }

// pdbx: class template (40 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2, typename T3>
class Asura_ConstIterator_HashTable {
public:
    typedef Asura_ConstIterator_HashTable<T1, T2, T3> THIS_CLASS;
    typedef T1 CollectionType;
    typedef Asura_IteratorTag_Forward CategoryType;
    typedef T2 DataType;
    Asura_ConstIterator_HashTable(const Asura_ConstIterator_HashTable<T1, T2, T3> &);
    Asura_ConstIterator_HashTable<T1, T2, T3> &operator=(const Asura_ConstIterator_HashTable<T1, T2, T3> &);
    const Asura_ConstIterator_HashTable<T1, T2, T3> &operator++();
    Asura_ConstIterator_HashTable<T1, T2, T3> operator++(int);
    void Next();
    typename T1::KeyType GetKey() const;
    const T2 &GetData() const;
    const T2 *GetDataPointer() const;
    const T3 *GetCurrentNode() const;
    bool IsIterating() const;
    bool IsDone() const;
    bool IsValid() const;
    bool IsInvalid() const;
    bool operator==(const Asura_ConstIterator_HashTable<T1, T2, T3> &) const;
    bool operator!=(const Asura_ConstIterator_HashTable<T1, T2, T3> &) const;
protected:
    /* 0x0000 */ const T1 *m_pxCollection;
    /* 0x0004 */ unsigned int m_uBucketNum;
    /* 0x0008 */ T3 *m_pxNode;
    // pdbx: omitted 4 method(s) with varying/trait-dependent signatures
};

// pdbx: class template (37 instances in PDB); trait-varying methods omitted
template <typename T1, typename T2, typename T3>
class Asura_Iterator_HashTable : public Asura_ConstIterator_HashTable<T1, T2, T3> {
public:
    typedef Asura_Iterator_HashTable<T1, T2, T3> THIS_CLASS;
    typedef Asura_ConstIterator_HashTable<T1, T2, T3> PARENT;
    typedef T1 CollectionType;
    typedef Asura_IteratorTag_Forward CategoryType;
    typedef T2 DataType;
    Asura_Iterator_HashTable(const Asura_Iterator_HashTable<T1, T2, T3> &);
    Asura_Iterator_HashTable<T1, T2, T3> &operator=(const Asura_Iterator_HashTable<T1, T2, T3> &);
    T2 &GetData() const;
    T2 *GetDataPointer() const;
    T3 *GetCurrentNode() const;
    // pdbx: omitted 3 method(s) with varying/trait-dependent signatures
};
