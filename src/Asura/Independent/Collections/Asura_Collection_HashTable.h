#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_CollectionHelper_Allocation.h"
#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Collections/Asura_Iterator_HashTable.h"
#include "Collections/Asura_Pair.h"
#include "Core/Asura_Maths.h"

struct Asura_CollectionTag_UnsortedKeyData;

template <typename T>
struct Asura_Default_Hash {
    // match: 0x00B859E0
    unsigned int operator()(T uKey, unsigned int /*uLN2BucketsSize*/) { return static_cast<unsigned int>(uKey); }
};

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
    Asura_CollectionNode_HashTable(const T1 xKey, typename Asura_CollectionParamType<T2>::Type xData)
        : m_pxNext(NULL), m_xKeyDataPair(xKey, xData) {}
    const T1 &GetKey() const { return m_xKeyDataPair.GetValue1(); }
    void GetKey(T1 &xKey) const { xKey = m_xKeyDataPair.GetValue1(); }
    T2 &GetData() { return m_xKeyDataPair.GetValue2(); }
    const T2 &GetData() const { return m_xKeyDataPair.GetValue2(); }
    // match: 0x00D4F3A0
    void GetData(T2 *&pxData) { pxData = m_xKeyDataPair.GetPointer2(); }
    void GetData(const T2 *&pxData) const { pxData = m_xKeyDataPair.GetPointer2(); }
    void GetData(Asura_Pair<T1, T2> *&pxData) { pxData = &m_xKeyDataPair; }
    void GetData(const Asura_Pair<T1, T2> *&pxData) const { pxData = &m_xKeyDataPair; }
    Asura_CollectionNode_HashTable<T1, T2> *&GetNext() { return m_pxNext; }
    Asura_CollectionNode_HashTable<T1, T2> *GetNext() const { return m_pxNext; }
    void SetNext(Asura_CollectionNode_HashTable<T1, T2> *pxNext) { m_pxNext = pxNext; }
private:
    Asura_CollectionNode_HashTable<T1, T2> *m_pxNext;
    Asura_Pair<T1, T2> m_xKeyDataPair;
    Asura_CollectionNode_HashTable<T1, T2> &operator=(const Asura_CollectionNode_HashTable<T1, T2> &);
};

template <typename T1, typename T2, typename T3 = Asura_Default_Hash<T1> >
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
    typedef Asura_Collection PARENT;

    friend class Asura_ConstIterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> >;
    friend class Asura_Iterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> >;
    friend class Asura_ConstIterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, Asura_Pair<T1, T2>, Asura_CollectionNode_HashTable<T1, T2> >;

    // match: 0x00D501D0
    Asura_Collection_HashTable(const unsigned int uNumBuckets = 256, Asura_CollectionHelper_Allocation *pxAllocator = NULL)
        : Asura_Collection(pxAllocator)
        , m_ppBucketArray(NULL)
        , m_uBucketsSize(0)
        , m_iNumberOfNodes(0)
    {
        SetNumBuckets(uNumBuckets);
    }

    // match: 0x00D50760
    ~Asura_Collection_HashTable()
    {
        Release();
    }

    Asura_Collection_HashTable<T1, T2, T3> &operator=(const Asura_Collection_HashTable<T1, T2, T3> &);
    void SetNumBuckets(const unsigned int uNumBuckets);
    bool Insert(const T1 xKey, typename Asura_CollectionParamType<T2>::Type xData);
    bool Insert(const Asura_Pair<T1, T2> &);
    Iterator InsertReturningIterator(const T1 xKey, typename Asura_CollectionParamType<T2>::Type xData);
    Iterator InsertReturningIterator(const Asura_Pair<T1, T2> &);
    void Clear();
    void Release();
    bool Erase(const T1 xKey);
    bool Erase(Iterator &xIter);
    T2 *Find(const T1 xKey) const;
    bool Contains(const T1 xKey) const;
    unsigned int GetSize() const { return m_iNumberOfNodes; }
    // match: 0x00D4FB20
    bool IsEmpty() const { return m_iNumberOfNodes == 0; }
    Iterator GetBegin();
    ConstIterator GetBegin() const;
    Iterator GetEnd();
    ConstIterator GetEnd() const;
    // match: 0x00D4F080
    Iterator BeginIteration() { return GetBegin(); }
    ConstIterator BeginIteration() const { return GetBegin(); }
    SaveIterator BeginSaveIteration() const;

private:
    Asura_CollectionNode_HashTable<T1, T2> **m_ppBucketArray;
    unsigned int m_uBucketsSize;
    unsigned int m_uLN2BucketsSize;
    int m_iNumberOfNodes;
    Node *AllocateNode(const T1 xKey, typename Asura_CollectionParamType<T2>::Type xData);
    void DeallocateNode(Asura_CollectionNode_HashTable<T1, T2> *pxNode);
    void AllocateBuckets();
    void DeallocateBuckets();
    unsigned int Hash(const T1 xKey) const;
    unsigned int InsertReturningBucket(const T1 xKey, typename Asura_CollectionParamType<T2>::Type xData);
};

template <typename T1, typename T2, typename T3>
// match: 0x00D50260
void Asura_Collection_HashTable<T1, T2, T3>::SetNumBuckets(const unsigned int uNumBuckets)
{
    if (Asura_Maths::IsPowerOf2(uNumBuckets)) {
        Release();
        m_uBucketsSize = uNumBuckets;
        m_uLN2BucketsSize = Asura_Maths::GetCeilPow2(uNumBuckets);
        AllocateBuckets();
    } else {
























































































































































































































































































































        ASURA_ASSERTF(false, "Number of buckets in a hash-table MUST be a power-of-2 (currently %d).", uNumBuckets);
    }
}

template <typename T1, typename T2, typename T3>
// match: 0x00D4F7A0
typename Asura_Collection_HashTable<T1, T2, T3>::Iterator Asura_Collection_HashTable<T1, T2, T3>::GetBegin()
{
    return Asura_CollectionIterator_Factory<Iterator>::Create(*this);
}

template <typename T1, typename T2, typename T3>
// match: 0x00D4F5E0
void Asura_Collection_HashTable<T1, T2, T3>::Clear()
{
    for (unsigned int u = 0; u < m_uBucketsSize; ++u) {
        Node *pxNode = m_ppBucketArray[u];
        while (pxNode != NULL) {
            Node *pxNext = pxNode->GetNext();
            DeallocateNode(pxNode);
            pxNode = pxNext;
        }
        m_ppBucketArray[u] = NULL;
    }
}

template <typename T1, typename T2, typename T3>
// match: 0x00D50460
void Asura_Collection_HashTable<T1, T2, T3>::Release()
{
    Clear();
    DeallocateBuckets();
}

template <typename T1, typename T2, typename T3>
// match: 0x00D4F6B0
T2 *Asura_Collection_HashTable<T1, T2, T3>::Find(const T1 xKey) const
{
    unsigned int uBucket = Hash(xKey);
    for (Node *pxNode = m_ppBucketArray[uBucket]; pxNode != NULL; pxNode = pxNode->GetNext()) {
        if (xKey == pxNode->GetKey()) {
            T2 *pxData;
            pxNode->GetData(pxData);
            return pxData;
        }
    }
    return NULL;
}

template <typename T1, typename T2, typename T3>
// match: 0x00D4FA10
void Asura_Collection_HashTable<T1, T2, T3>::DeallocateNode(Asura_CollectionNode_HashTable<T1, T2> *pxNode)
{
    if (pxNode == NULL) {
        return;
    }
    if (m_pxAllocator == NULL) {
        delete pxNode;
    } else {
        pxNode->~Node();
        m_pxAllocator->Deallocate(pxNode);
    }
    --m_iNumberOfNodes;
}

template <typename T1, typename T2, typename T3>
bool Asura_Collection_HashTable<T1, T2, T3>::Insert(const T1 xKey, typename Asura_CollectionParamType<T2>::Type xData)
{
    const unsigned int uBucket = InsertReturningBucket(xKey, xData);
    return uBucket < m_uBucketsSize;
}

template <typename T1, typename T2, typename T3>
typename Asura_Collection_HashTable<T1, T2, T3>::Iterator Asura_Collection_HashTable<T1, T2, T3>::InsertReturningIterator(const T1 xKey, typename Asura_CollectionParamType<T2>::Type xData)
{
    const unsigned int uBucket = InsertReturningBucket(xKey, xData);
    if (uBucket < m_uBucketsSize) {
        Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Node> xInitial(uBucket, m_ppBucketArray[uBucket]);
        return Asura_CollectionIterator_Factory<Iterator>::Create(*this, &xInitial);
    } else {
        return Asura_CollectionIterator_Factory<Iterator>::CreateInvalid(*this);
    }
}



























template <typename T1, typename T2, typename T3>
bool Asura_Collection_HashTable<T1, T2, T3>::Erase(const T1 xKey)
{
    const unsigned int uBucket = Hash(xKey);
    if (uBucket < m_uBucketsSize) {
        for (Node **ppxNode = &m_ppBucketArray[uBucket]; *ppxNode != NULL; ppxNode = &(*ppxNode)->GetNext()) {
            Node *pxNode = *ppxNode;
            if (xKey == pxNode->GetKey()) {
                *ppxNode = pxNode->GetNext();
                DeallocateNode(pxNode);
                return true;
            }
        }
    } else {
        ASURA_ASSERT(false, "Unexpected bucket found from hashing the key.");
    }
    return false;
}

template <typename T1, typename T2, typename T3>
bool Asura_Collection_HashTable<T1, T2, T3>::Erase(Iterator &xIter)
{
    if (xIter.IsValid()) {
        const T1 xKey = xIter.GetKey();
        xIter.Next();
        return Erase(xKey);
    } else {
        return false;
    }
}

template <typename T1, typename T2, typename T3>
bool Asura_Collection_HashTable<T1, T2, T3>::Contains(const T1 xKey) const
{
    return Find(xKey) != NULL;
}



































































































template <typename T1, typename T2, typename T3>
typename Asura_Collection_HashTable<T1, T2, T3>::Node *Asura_Collection_HashTable<T1, T2, T3>::AllocateNode(const T1 xKey, typename Asura_CollectionParamType<T2>::Type xData)
{
    Node *pxNewNode;
    if (m_pxAllocator == NULL) {
        pxNewNode = new Node(xKey, xData);
    } else {
        m_pxAllocator->Allocate<Node>(pxNewNode);
        if (pxNewNode != NULL) {
#include "Core/Asura_MemoryManagement_DebugOff.h"
            new (pxNewNode) Node(xKey, xData);
#include "Core/Asura_MemoryManagement_DebugOn.h"
        }
    }
    if (pxNewNode != NULL) {
        ++m_iNumberOfNodes;
    }
    return pxNewNode;
}






























template <typename T1, typename T2, typename T3>
// match: 0x00D504C0
void Asura_Collection_HashTable<T1, T2, T3>::AllocateBuckets()
{
    DeallocateBuckets();
    if (m_pxAllocator == NULL) {

        m_ppBucketArray = new Node *[m_uBucketsSize];
    } else {
        m_pxAllocator->AllocateArray(m_ppBucketArray, m_uBucketsSize);
    }
    for (unsigned int u = 0; u < m_uBucketsSize; ++u) {
        m_ppBucketArray[u] = NULL;
    }
}

template <typename T1, typename T2, typename T3>
// match: 0x00D505C0
void Asura_Collection_HashTable<T1, T2, T3>::DeallocateBuckets()
{
    if (m_ppBucketArray == NULL) {
        return;
    }
    if (m_pxAllocator == NULL) {
        delete[] m_ppBucketArray;
    } else {
        m_pxAllocator->DeallocateArray(m_ppBucketArray);
    }
    m_ppBucketArray = NULL;
    m_iNumberOfNodes = 0;
}

template <typename T1, typename T2, typename T3>
// match: 0x00C29A30
unsigned int Asura_Collection_HashTable<T1, T2, T3>::Hash(const T1 xKey) const
{
    return T3()(xKey, m_uLN2BucketsSize) & (m_uBucketsSize - 1);
}













template <typename T1, typename T2, typename T3>
unsigned int Asura_Collection_HashTable<T1, T2, T3>::InsertReturningBucket(const T1 xKey, typename Asura_CollectionParamType<T2>::Type xData)
{
    if (m_ppBucketArray == NULL) {
        ASURA_ASSERT(false, "Cannot insert - hash-table has not been initialised.");
        return m_uBucketsSize;
    } else {
        const unsigned int uBucket = Hash(xKey);
        if (uBucket < m_uBucketsSize) {
            for (Node *pxNode = m_ppBucketArray[uBucket]; pxNode != NULL; pxNode = pxNode->GetNext()) {
                if (xKey == pxNode->GetKey()) {
                    return m_uBucketsSize;
                }
            }
            Node *pxNewNode = AllocateNode(xKey, xData);
            if (pxNewNode == NULL) {
                return m_uBucketsSize;
            } else {
                Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Node> xInitial(uBucket, pxNewNode);
                pxNewNode->SetNext(m_ppBucketArray[uBucket]);
                m_ppBucketArray[uBucket] = pxNewNode;
                return uBucket;
            }
        } else {














            ASURA_ASSERTF(false, "Unexpected bucket found (%d) from hashing the key.", uBucket);
            return m_uBucketsSize;
        }
    }
}
