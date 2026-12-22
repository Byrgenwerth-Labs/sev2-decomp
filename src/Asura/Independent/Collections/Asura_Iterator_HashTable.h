#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"

namespace Asura_CollectionHelper_Algorithms { namespace Implementation {
template <typename T>
class HashTable_InitialData {
public:
    // match: 0x00D25DC0
    HashTable_InitialData(const unsigned int uBucket, T *pxNode) : m_uBucket(uBucket), m_pxNode(pxNode) {}
private:
    HashTable_InitialData();
    HashTable_InitialData(const Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<T> &);
public:
    unsigned int GetBucket() const { return m_uBucket; }
    T *GetNode() const { return m_pxNode; }
private:
    /* 0x0000 */ unsigned int m_uBucket;
    /* 0x0004 */ T *m_pxNode;
    Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<T> &operator=(const Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<T> &);
};
} }

template <typename T1, typename T2, typename T3>
class Asura_ConstIterator_HashTable {
    friend class Asura_CollectionIterator_Factory<Asura_ConstIterator_HashTable<T1, T2, T3> >;
public:
    typedef Asura_ConstIterator_HashTable<T1, T2, T3> THIS_CLASS;
    typedef T1 CollectionType;
    typedef Asura_IteratorTag_Forward CategoryType;
    typedef T2 DataType;
    typedef typename T1::KeyType KeyType;
    typedef T3 NodeType;

    Asura_ConstIterator_HashTable(const Asura_ConstIterator_HashTable<T1, T2, T3> &xOther);
    Asura_ConstIterator_HashTable<T1, T2, T3> &operator=(const Asura_ConstIterator_HashTable<T1, T2, T3> &);
    const Asura_ConstIterator_HashTable<T1, T2, T3> &operator++();
    Asura_ConstIterator_HashTable<T1, T2, T3> operator++(int);
    void Next();
    // match: 0x00D22570
    const T2 &GetData() const
    {
        const T2 *pxData;
        m_pxNode->GetData(pxData);
        return *pxData;
    }
    const T2 *GetDataPointer() const;
    const T3 *GetCurrentNode() const { return m_pxNode; }
    // match: 0x00CF2A80
    KeyType GetKey() const { return m_pxNode->GetKey(); }
    // match: 0x00D22610
    bool IsIterating() const { return m_pxNode != NULL; }
    // match: 0x00CF1F20
    bool IsDone() const { return m_pxNode == NULL; }
    // match: 0x00D22660
    bool IsValid() const { return IsIterating(); }
    // match: 0x00EC1DC0
    bool IsInvalid() const { return !IsIterating(); }
    bool operator==(const Asura_ConstIterator_HashTable<T1, T2, T3> &) const;
    bool operator!=(const Asura_ConstIterator_HashTable<T1, T2, T3> &) const;
protected:
    Asura_ConstIterator_HashTable(const bool bValid, const T1 &xCollection);
    template <typename TNode>
    Asura_ConstIterator_HashTable(const T1 &xCollection, const Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<TNode> &xInitial);

    /* 0x0000 */ const T1 *m_pxCollection;
    /* 0x0004 */ unsigned int m_uBucketNum;
    /* 0x0008 */ T3 *m_pxNode;
};

template <typename T1, typename T2, typename T3>
class Asura_Iterator_HashTable : public Asura_ConstIterator_HashTable<T1, T2, T3> {
    friend class Asura_CollectionIterator_Factory<Asura_Iterator_HashTable<T1, T2, T3> >;
public:
    typedef Asura_Iterator_HashTable<T1, T2, T3> THIS_CLASS;
    typedef Asura_ConstIterator_HashTable<T1, T2, T3> PARENT;
    typedef T1 CollectionType;
    typedef Asura_IteratorTag_Forward CategoryType;
    typedef T2 DataType;
    typedef T3 NodeType;

    // match: 0x00D226B0
    Asura_Iterator_HashTable(const Asura_Iterator_HashTable<T1, T2, T3> &xOther) : PARENT(xOther) {}
    Asura_Iterator_HashTable<T1, T2, T3> &operator=(const Asura_Iterator_HashTable<T1, T2, T3> &);
    // match: 0x00D22710
    T2 &GetData() const
    {
        T2 *pxData;
        this->m_pxNode->GetData(pxData);
        return *pxData;
    }
    T2 *GetDataPointer() const;
    T3 *GetCurrentNode() const { return this->m_pxNode; }

protected:
    // match: 0x00D25B90
    Asura_Iterator_HashTable(const bool bValid, T1 &xCollection) : PARENT(bValid, xCollection) {}
    // match: 0x00CF3D10
    template <typename TNode>
    Asura_Iterator_HashTable(T1 &xCollection, Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<TNode> &xInitial) : PARENT(xCollection, xInitial) {}
};

// match: 0x00D26C60
template <typename T1, typename T2, typename T3>
inline Asura_ConstIterator_HashTable<T1, T2, T3>::Asura_ConstIterator_HashTable(const bool bValid, const T1 &xCollection)
    : m_pxCollection(&xCollection)
    , m_uBucketNum(0u)
    , m_pxNode(bValid ? xCollection.m_ppBucketArray[0] : NULL)
{
    if (bValid) {
        while (m_pxNode == NULL && ++m_uBucketNum < m_pxCollection->m_uBucketsSize) {
            m_pxNode = m_pxCollection->m_ppBucketArray[m_uBucketNum];
        }
    }
}

// match: 0x00CF44C0
template <typename T1, typename T2, typename T3>
template <typename TNode>
inline Asura_ConstIterator_HashTable<T1, T2, T3>::Asura_ConstIterator_HashTable(const T1 &xCollection, const Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<TNode> &xInitial)
    : m_pxCollection(&xCollection)
    , m_uBucketNum(xInitial.GetBucket())
    , m_pxNode(const_cast<T3 *>(xInitial.GetNode()))
{
    while (m_pxNode == NULL && ++m_uBucketNum < m_pxCollection->m_uBucketsSize) {
        m_pxNode = m_pxCollection->m_ppBucketArray[m_uBucketNum];
    }
}

// match: 0x00D23B90
template <typename T1, typename T2, typename T3>
inline Asura_ConstIterator_HashTable<T1, T2, T3>::Asura_ConstIterator_HashTable(const Asura_ConstIterator_HashTable<T1, T2, T3> &xOther)
    : m_pxCollection(xOther.m_pxCollection)
    , m_uBucketNum(xOther.m_uBucketNum)
    , m_pxNode(xOther.m_pxNode)
{
}

// match: 0x00D23C00
template <typename T1, typename T2, typename T3>
inline void Asura_ConstIterator_HashTable<T1, T2, T3>::Next()
{
    T3 *pxNode = m_pxNode;
    if (pxNode == NULL) {
        return;
    }
    pxNode = pxNode->GetNext();
    unsigned int uCurrentBucket = m_uBucketNum;
    const unsigned int uNumberOfBuckets = m_pxCollection->m_uBucketsSize;
    while (pxNode == NULL && ++uCurrentBucket < uNumberOfBuckets) {
        pxNode = m_pxCollection->m_ppBucketArray[uCurrentBucket];
    }
    m_pxNode = pxNode;
    m_uBucketNum = uCurrentBucket;
}
