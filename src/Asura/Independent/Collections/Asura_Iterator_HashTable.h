#pragma once

#include "Collections/Asura_CollectionHelper_Iteration.h"

struct Asura_IteratorTag_Forward;

namespace Asura_CollectionHelper_Algorithms { namespace Implementation {
template <typename T>
class HashTable_InitialData {
public:
    HashTable_InitialData(const unsigned int uBucket, T *pxNode) : m_uBucket(uBucket), m_pxNode(pxNode) {}
private:
    HashTable_InitialData();
    HashTable_InitialData(const Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<T> &);
public:
    unsigned int GetBucket() const { return m_uBucket; }
    T *GetNode() const { return m_pxNode; }
private:
    unsigned int m_uBucket;
    T *m_pxNode;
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

    Asura_ConstIterator_HashTable(const Asura_ConstIterator_HashTable<T1, T2, T3> &xOther)
        : m_pxCollection(xOther.m_pxCollection), m_uBucketNum(xOther.m_uBucketNum), m_pxNode(xOther.m_pxNode)
    {
    }
    Asura_ConstIterator_HashTable<T1, T2, T3> &operator=(const Asura_ConstIterator_HashTable<T1, T2, T3> &);
    const Asura_ConstIterator_HashTable<T1, T2, T3> &operator++();
    Asura_ConstIterator_HashTable<T1, T2, T3> operator++(int);

    // match: 0x00D4F850
    void Next()
    {
        T3 *pxNode = m_pxNode;
        if (pxNode == NULL) {
            return;
        }
        pxNode = pxNode->GetNext();
        unsigned int uBucketNum = m_uBucketNum;
        unsigned int uBucketsSize = m_pxCollection->m_uBucketsSize;
        while (pxNode == NULL && ++uBucketNum < uBucketsSize) {
            pxNode = m_pxCollection->m_ppBucketArray[uBucketNum];
        }
        m_pxNode = pxNode;
        m_uBucketNum = uBucketNum;
    }

    const T2 &GetData() const
    {
        const T2 *pxData;
        m_pxNode->GetData(pxData);
        return *pxData;
    }
    const T2 *GetDataPointer() const
    {
        const T2 *pxData;
        m_pxNode->GetData(pxData);
        return pxData;
    }
    typename T1::KeyType GetKey() const { return m_pxNode->GetKey(); }
    const T3 *GetCurrentNode() const { return m_pxNode; }
    bool IsIterating() const { return m_pxNode != NULL; }
    // match: 0x00D4F290
    bool IsDone() const { return m_pxNode == NULL; }
    bool IsValid() const { return IsIterating(); }
    bool IsInvalid() const { return !IsIterating(); }
    bool operator==(const Asura_ConstIterator_HashTable<T1, T2, T3> &) const;
    bool operator!=(const Asura_ConstIterator_HashTable<T1, T2, T3> &) const;

protected:
    template <typename InitialNodeT>
    Asura_ConstIterator_HashTable(const T1 &xCollection, const Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<InitialNodeT> &xInitial)
        : m_pxCollection(&xCollection)
        , m_uBucketNum(xInitial.GetBucket())
        , m_pxNode(xInitial.GetNode())
    {
        while (m_pxNode == NULL && ++m_uBucketNum < m_pxCollection->m_uBucketsSize) {
            m_pxNode = m_pxCollection->m_ppBucketArray[m_uBucketNum];
        }
    }

    // match: 0x00D4FF10
    Asura_ConstIterator_HashTable(const bool bBegin, const T1 &xCollection)
        : m_pxCollection(&xCollection)
        , m_uBucketNum(0)
        , m_pxNode(bBegin ? xCollection.m_ppBucketArray[0] : NULL)
    {
        if (bBegin) {
            while (m_pxNode == NULL && ++m_uBucketNum < m_pxCollection->m_uBucketsSize) {
                m_pxNode = m_pxCollection->m_ppBucketArray[m_uBucketNum];
            }
        }
    }

    const T1 *m_pxCollection;
    unsigned int m_uBucketNum;
    T3 *m_pxNode;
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

    Asura_Iterator_HashTable<T1, T2, T3> &operator=(const Asura_Iterator_HashTable<T1, T2, T3> &);

    // match: 0x00D4F1F0
    T2 &GetData() const
    {
        T2 *pxData;
        this->m_pxNode->GetData(pxData);
        return *pxData;
    }

    T2 *GetDataPointer() const
    {
        T2 *pxData;
        this->m_pxNode->GetData(pxData);
        return pxData;
    }
    T3 *GetCurrentNode() const { return this->m_pxNode; }

protected:
    template <typename InitialNodeT>
    Asura_Iterator_HashTable(T1 &xCollection, Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<InitialNodeT> &xInitial)
        : Asura_ConstIterator_HashTable<T1, T2, T3>(xCollection, xInitial)
    {
    }

    // match: 0x00D4FC30
    Asura_Iterator_HashTable(const bool bBegin, T1 &xCollection)
        : Asura_ConstIterator_HashTable<T1, T2, T3>(bBegin, xCollection)
    {
    }
};
