#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Iterator_HashTable.h"
#include "Collections/Asura_Pair.h"
#include "Core/Asura_Maths.h"
#include <new>
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#ifdef new
#define ASURA_HASHTABLE_RESTORE_DEBUG_NEW
#include "Core/Asura_MemoryManagement_DebugOff.h"
#endif

// guess: parameter-passing trait matching PDB's by-value for scalars/pointers and const-ref for aggregates.
template <class T> struct Asura_Collection_HashTable_Param { typedef const T &Type; };
template <class T> struct Asura_Collection_HashTable_Param<T *> { typedef T *const Type; };
template <> struct Asura_Collection_HashTable_Param<bool> { typedef const bool Type; };
template <> struct Asura_Collection_HashTable_Param<char> { typedef const char Type; };
template <> struct Asura_Collection_HashTable_Param<unsigned char> { typedef const unsigned char Type; };
template <> struct Asura_Collection_HashTable_Param<short> { typedef const short Type; };
template <> struct Asura_Collection_HashTable_Param<unsigned short> { typedef const unsigned short Type; };
template <> struct Asura_Collection_HashTable_Param<int> { typedef const int Type; };
template <> struct Asura_Collection_HashTable_Param<unsigned int> { typedef const unsigned int Type; };
template <> struct Asura_Collection_HashTable_Param<long> { typedef const long Type; };
template <> struct Asura_Collection_HashTable_Param<unsigned long> { typedef const unsigned long Type; };
template <> struct Asura_Collection_HashTable_Param<float> { typedef const float Type; };
template <> struct Asura_Collection_HashTable_Param<double> { typedef const double Type; };
template <class T> struct Asura_Collection_HashTable_Param<Asura_ConstReferenceWrapper<T> > { typedef const Asura_ConstReferenceWrapper<T> Type; };






















































template <typename T1, typename T2> class Asura_CollectionNode_HashTable;

template <typename T1, typename T2, typename T3>
class Asura_Collection_HashTable : public Asura_Collection {
    friend class Asura_ConstIterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> >;
    friend class Asura_Iterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, T2, Asura_CollectionNode_HashTable<T1, T2> >;
    friend class Asura_ConstIterator_HashTable<Asura_Collection_HashTable<T1, T2, T3>, Asura_Pair<T1, T2>, Asura_CollectionNode_HashTable<T1, T2> >;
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



    Asura_Collection_HashTable(const Asura_Collection_HashTable<T1, T2, T3> &xOther);
    Asura_Collection_HashTable(const unsigned int uNumBuckets, Asura_CollectionHelper_Allocation *pxAllocator = 0);

    Asura_Collection_HashTable(Asura_CollectionHelper_Allocation *pxAllocator = 0);
    ~Asura_Collection_HashTable();
    Asura_Collection_HashTable<T1, T2, T3> &operator=(const Asura_Collection_HashTable<T1, T2, T3> &xOther);
    void SetNumBuckets(const unsigned int uNumBuckets);
    bool Insert(typename Asura_Collection_HashTable_Param<T1>::Type xKey, typename Asura_Collection_HashTable_Param<T2>::Type xData);
    bool Insert(const Asura_Pair<T1, T2> &xData);
    Iterator InsertReturningIterator(typename Asura_Collection_HashTable_Param<T1>::Type xKey, typename Asura_Collection_HashTable_Param<T2>::Type xData);
    Iterator InsertReturningIterator(const Asura_Pair<T1, T2> &xData);
    void Clear();
    void Release();
    bool Erase(Iterator &xIter);
    bool Erase(typename Asura_Collection_HashTable_Param<T1>::Type xKey);
    T2 *Find(typename Asura_Collection_HashTable_Param<T1>::Type xKey) const;
    ConstIterator FindIterator(typename Asura_Collection_HashTable_Param<T1>::Type xKey) const;
    Iterator FindIterator(typename Asura_Collection_HashTable_Param<T1>::Type xKey);
    bool Contains(typename Asura_Collection_HashTable_Param<T1>::Type xKey) const;












    // match: 0x00D22330
    unsigned int GetSize() const { return m_iNumberOfNodes; }
    // match: 0x00B842F0
    bool IsEmpty() const { return m_iNumberOfNodes == 0; }

    Iterator GetBegin();
    ConstIterator GetBegin() const;
    Iterator GetEnd();
    ConstIterator GetEnd() const;







    // match: 0x00D224B0
    Iterator BeginIteration() { return GetBegin(); }
    // match: 0x00D22510
    ConstIterator BeginIteration() const { return GetBegin(); }
    SaveIterator BeginSaveIteration() const;
    typedef Asura_Collection PARENT;
private:
    /* 0x0004 */ Node **m_ppBucketArray;
    /* 0x0008 */ unsigned int m_uBucketsSize;
    /* 0x000C */ unsigned int m_uLN2BucketsSize;
    /* 0x0010 */ int m_iNumberOfNodes;
    Node *AllocateNode(typename Asura_Collection_HashTable_Param<T1>::Type xKey, typename Asura_Collection_HashTable_Param<T2>::Type xData);
    void DeallocateNode(Node *pxNode);
    void AllocateBuckets();
    void DeallocateBuckets();
    unsigned int Hash(typename Asura_Collection_HashTable_Param<T1>::Type xKey) const;
    unsigned int InsertReturningBucket(typename Asura_Collection_HashTable_Param<T1>::Type xKey, typename Asura_Collection_HashTable_Param<T2>::Type xData);
};
























































































template <typename T>
struct Asura_Default_Hash {

    // match: 0x00C192A0
    unsigned int operator()(const T &xKey, unsigned int uLN2BucketsSize) { return xKey.GetHashID(); }
};
template <>
struct Asura_Default_Hash<int> {

    // match: 0x00D24810
    unsigned int operator()(int iKey, unsigned int uLN2BucketsSize) { return Asura_Maths::Abs(iKey); }
};
template <>
struct Asura_Default_Hash<unsigned int> {

    // match: 0x00B859E0
    unsigned int operator()(unsigned int uKey, unsigned int uLN2BucketsSize) { return uKey; }
};

template <typename T>
struct Asura_Default_Hash<T *> {
    unsigned int operator()(T *xKey, unsigned int uLN2BucketsSize) { return reinterpret_cast<unsigned int>(xKey); } // RULE-EXCEPTION: R4, pointer hash converts pointer to unsigned int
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
    Asura_CollectionNode_HashTable(typename Asura_Collection_HashTable_Param<T1>::Type xKey, typename Asura_Collection_HashTable_Param<T2>::Type xData);
    Asura_CollectionNode_HashTable(typename Asura_Collection_HashTable_Param<T1>::Type xKey);
    // match: 0x00D242E0
    const T1 &GetKey() const { return m_xKeyDataPair.GetValue1(); }
    void GetKey(T1 &xKey) const { xKey = m_xKeyDataPair.GetValue1(); }
    T2 &GetData() { return m_xKeyDataPair.GetValue2(); }
    // match: 0x012B3B10
    const T2 &GetData() const { return m_xKeyDataPair.GetValue2(); }
    void GetData(Asura_Pair<T1, T2> *&pxPair) { pxPair = &m_xKeyDataPair; }
    // match: 0x01295720
    void GetData(T2 *&pxData) { pxData = m_xKeyDataPair.GetPointer2(); }
    // match: 0x01295780
    void GetData(const T2 *&pxData) const { pxData = m_xKeyDataPair.GetPointer2(); }
    // match: 0x012B7250
    void GetData(const Asura_Pair<T1, T2> *&pxPair) const { pxPair = &m_xKeyDataPair; }
    void SetData(typename Asura_Collection_HashTable_Param<T2>::Type xData);
    // match: 0x00B85620
    Asura_CollectionNode_HashTable<T1, T2> *&GetNext() { return m_pxNext; }
    // match: 0x012B3BB0
    Asura_CollectionNode_HashTable<T1, T2> *GetNext() const { return m_pxNext; }
    // match: 0x00D25A40
    void SetNext(Asura_CollectionNode_HashTable<T1, T2> *pxNewNext) { m_pxNext = pxNewNext; }
private:
    /* 0x0000 */ Asura_CollectionNode_HashTable<T1, T2> *m_pxNext;
    /* 0x0004 */ Asura_Pair<T1, T2> m_xKeyDataPair;
    Asura_CollectionNode_HashTable<T1, T2> &operator=(const Asura_CollectionNode_HashTable<T1, T2> &);
};

















// match: 0x00C0B930
template <typename T1, typename T2, typename T3>
inline Asura_Collection_HashTable<T1, T2, T3>::Asura_Collection_HashTable(Asura_CollectionHelper_Allocation *pxAllocator)
    : Asura_Collection(pxAllocator), m_ppBucketArray(NULL), m_uBucketsSize(0u), m_iNumberOfNodes(0)
{
}




// match: 0x00D230E0
template <typename T1, typename T2, typename T3>
inline Asura_Collection_HashTable<T1, T2, T3>::Asura_Collection_HashTable(const unsigned int uNumBuckets, Asura_CollectionHelper_Allocation *pxAllocator)
    : Asura_Collection(pxAllocator), m_ppBucketArray(NULL), m_uBucketsSize(0u), m_iNumberOfNodes(0)
{
    SetNumBuckets(uNumBuckets);
}



// match: 0x012ADB00
template <typename T1, typename T2, typename T3>
inline Asura_Collection_HashTable<T1, T2, T3>::Asura_Collection_HashTable(const Asura_Collection_HashTable<T1, T2, T3> &xOther)
    : Asura_Collection(xOther), m_ppBucketArray(NULL), m_uBucketsSize(0u), m_iNumberOfNodes(0)
{
    operator=(xOther);
}
// match: 0x00D23170
template <typename T1, typename T2, typename T3>
inline Asura_Collection_HashTable<T1, T2, T3>::~Asura_Collection_HashTable()
{
    Release();
}

// match: 0x012ADC10
template <typename T1, typename T2, typename T3>
inline Asura_Collection_HashTable<T1, T2, T3> &Asura_Collection_HashTable<T1, T2, T3>::operator=(const Asura_Collection_HashTable<T1, T2, T3> &xOther)
{
    if (&xOther == this) {

        return *this;
    }

    if (m_uBucketsSize != xOther.m_uBucketsSize) {

        m_uBucketsSize = xOther.m_uBucketsSize; // BUG: m_uLN2BucketsSize keeps its old value, and the nodes leak: only the buckets are deallocated
        DeallocateBuckets();
        AllocateBuckets();

    } else {

        Clear();
    }

    for (unsigned int u = 0u; u < m_uBucketsSize; ++u) {

        Node **pxInsertNode = &m_ppBucketArray[u];
        for (const Node *pxNode = xOther.m_ppBucketArray[u]; pxNode != NULL; pxNode = pxNode->GetNext()) {

            Node *pxNewNode = AllocateNode(pxNode->GetKey(), pxNode->GetData());
            if (pxNewNode != NULL) {

                *pxInsertNode = pxNewNode;
                pxInsertNode = &(*pxInsertNode)->GetNext();

            } else {

                return *this;
            }
        }
    }
    return *this;
}




// match: 0x00D24490
template <typename T1, typename T2, typename T3>
inline void Asura_Collection_HashTable<T1, T2, T3>::SetNumBuckets(const unsigned int uNumBuckets)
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




// match: 0x00D23B30
template <typename T1, typename T2, typename T3>
inline typename Asura_Collection_HashTable<T1, T2, T3>::Iterator Asura_Collection_HashTable<T1, T2, T3>::GetBegin()
{
    return Asura_CollectionIterator_Factory<Iterator>::Create(*this);
}
// match: 0x00D23AD0
template <typename T1, typename T2, typename T3>
inline typename Asura_Collection_HashTable<T1, T2, T3>::ConstIterator Asura_Collection_HashTable<T1, T2, T3>::GetBegin() const
{
    return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this);
}
// match: 0x012C5E60
template <typename T1, typename T2, typename T3>
inline typename Asura_Collection_HashTable<T1, T2, T3>::SaveIterator Asura_Collection_HashTable<T1, T2, T3>::BeginSaveIteration() const
{
    return Asura_CollectionIterator_Factory<SaveIterator>::Create(*this);
}
// match: 0x012C5DA0
template <typename T1, typename T2, typename T3>
inline typename Asura_Collection_HashTable<T1, T2, T3>::Iterator Asura_Collection_HashTable<T1, T2, T3>::GetEnd()
{
    Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Node> xInitial(m_uBucketsSize, NULL);

    return Asura_CollectionIterator_Factory<Iterator>::Create(*this, &xInitial);
}











// match: 0x00D13DB0
template <typename T1, typename T2, typename T3>
inline bool Asura_Collection_HashTable<T1, T2, T3>::Insert(const Asura_Pair<T1, T2> &xData)
{
    const T1 xKey = xData.GetValue1();
    const T2 *pxData = xData.GetPointer2();
    const unsigned int uBucket = InsertReturningBucket(xKey, *pxData);
    return uBucket < m_uBucketsSize;
}























// match: 0x00D231D0
template <typename T1, typename T2, typename T3>
inline bool Asura_Collection_HashTable<T1, T2, T3>::Insert(typename Asura_Collection_HashTable_Param<T1>::Type xKey, typename Asura_Collection_HashTable_Param<T2>::Type xData)
{
    const unsigned int uBucket = InsertReturningBucket(xKey, xData);
    return uBucket < m_uBucketsSize;
}
// match: 0x00B84F20
template <typename T1, typename T2, typename T3>
inline typename Asura_Collection_HashTable<T1, T2, T3>::Iterator Asura_Collection_HashTable<T1, T2, T3>::InsertReturningIterator(typename Asura_Collection_HashTable_Param<T1>::Type xKey, typename Asura_Collection_HashTable_Param<T2>::Type xData)
{
    const unsigned int uBucket = InsertReturningBucket(xKey, xData);
    if (uBucket < m_uBucketsSize) {
        Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Node> xInitial(uBucket, m_ppBucketArray[uBucket]);
        return Asura_CollectionIterator_Factory<Iterator>::Create(*this, &xInitial);
    } else {
        return Asura_CollectionIterator_Factory<Iterator>::CreateInvalid(*this);
    }

}













// match: 0x00D23310
template <typename T1, typename T2, typename T3>
inline bool Asura_Collection_HashTable<T1, T2, T3>::Erase(typename Asura_Collection_HashTable_Param<T1>::Type xKey)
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

// match: 0x00CF2310
template <typename T1, typename T2, typename T3>
inline bool Asura_Collection_HashTable<T1, T2, T3>::Erase(Iterator &xIter)
{
    if (xIter.IsValid()) {
        const KeyType xKey = xIter.GetKey();
        xIter.Next();
        return Erase(xKey);
    } else {
        return false;
    }
}




// match: 0x00D23240
template <typename T1, typename T2, typename T3>
inline void Asura_Collection_HashTable<T1, T2, T3>::Clear()
{
    for (unsigned int u = 0u; u < m_uBucketsSize; ++u) {

        for (Node *pxNode = m_ppBucketArray[u]; pxNode != NULL;) {

            Node *pxNextNode = pxNode->GetNext();
            DeallocateNode(pxNode);
            pxNode = pxNextNode;
        }
        m_ppBucketArray[u] = NULL;
    }
}



// match: 0x00D24690
template <typename T1, typename T2, typename T3>
inline void Asura_Collection_HashTable<T1, T2, T3>::Release()
{
    Clear();
    DeallocateBuckets();
}




// match: 0x00D23450
template <typename T1, typename T2, typename T3>
inline T2 *Asura_Collection_HashTable<T1, T2, T3>::Find(typename Asura_Collection_HashTable_Param<T1>::Type xKey) const
{
    const unsigned int uBucket = Hash(xKey);
    for (Node *pxNode = m_ppBucketArray[uBucket]; pxNode != NULL; pxNode = pxNode->GetNext()) {
        if (xKey == pxNode->GetKey()) {
            T2 *pxData;
            pxNode->GetData(pxData);
            return pxData;
        }
    }
    return NULL;
}

// match: 0x00CF2490
template <typename T1, typename T2, typename T3>
inline typename Asura_Collection_HashTable<T1, T2, T3>::Iterator Asura_Collection_HashTable<T1, T2, T3>::FindIterator(typename Asura_Collection_HashTable_Param<T1>::Type xKey)
{
    const unsigned int uBucket = Hash(xKey);
    if (uBucket < m_uBucketsSize) {
        for (Node *pxNode = m_ppBucketArray[uBucket]; pxNode != NULL; pxNode = pxNode->GetNext()) {
            if (xKey == pxNode->GetKey()) {
                Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Node> xInitial(uBucket, pxNode);
                return Asura_CollectionIterator_Factory<Iterator>::Create(*this, &xInitial);
            }
        }
    }
    return Asura_CollectionIterator_Factory<Iterator>::CreateInvalid(*this);
}






// match: 0x00F06C30
template <typename T1, typename T2, typename T3>
inline typename Asura_Collection_HashTable<T1, T2, T3>::ConstIterator Asura_Collection_HashTable<T1, T2, T3>::FindIterator(typename Asura_Collection_HashTable_Param<T1>::Type xKey) const
{
    const unsigned int uBucket = Hash(xKey);

    if (uBucket < m_uBucketsSize) {

        for (const Node *pxNode = m_ppBucketArray[uBucket]; pxNode != NULL; pxNode = pxNode->GetNext()) {

            if (xKey == pxNode->GetKey()) {

                Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<const Node> xInitial(uBucket, pxNode);

                return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this, &xInitial);
            }
        }
    }

    return Asura_CollectionIterator_Factory<ConstIterator>::CreateInvalid(*this);
}
// match: 0x00B84C10
template <typename T1, typename T2, typename T3>
inline bool Asura_Collection_HashTable<T1, T2, T3>::Contains(typename Asura_Collection_HashTable_Param<T1>::Type xKey) const
{
    return Find(xKey) != NULL;
}







// match: 0x00D25F30
template <typename T1, typename T2, typename T3>
inline typename Asura_Collection_HashTable<T1, T2, T3>::Node *Asura_Collection_HashTable<T1, T2, T3>::AllocateNode(typename Asura_Collection_HashTable_Param<T1>::Type xKey, typename Asura_Collection_HashTable_Param<T2>::Type xData)
{
    Node *pxNewNode;
    if (m_pxAllocator == NULL) {
        pxNewNode = new (__FILE__, __LINE__, 0) Node(xKey, xData);
    } else {
        m_pxAllocator->Allocate(pxNewNode);
        if (pxNewNode != NULL) {
            new (pxNewNode) Node(xKey, xData);
        }
    }

    if (pxNewNode != NULL) {
        ++m_iNumberOfNodes;
    }

    return pxNewNode;
}











// match: 0x00D246F0
template <typename T1, typename T2, typename T3>
inline void Asura_Collection_HashTable<T1, T2, T3>::DeallocateNode(Node *pxNode)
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




// match: 0x00D260C0
template <typename T1, typename T2, typename T3>
inline void Asura_Collection_HashTable<T1, T2, T3>::AllocateBuckets()
{
    DeallocateBuckets();
    if (m_pxAllocator == NULL) {
        m_ppBucketArray = new (__FILE__, __LINE__, 0) Node *[m_uBucketsSize];
    } else {
        m_pxAllocator->AllocateArray(m_ppBucketArray, m_uBucketsSize);
    }

    for (unsigned int u = 0u; u < m_uBucketsSize; ++u) {
        m_ppBucketArray[u] = NULL;
    }
}





// match: 0x00D261C0
template <typename T1, typename T2, typename T3>
inline void Asura_Collection_HashTable<T1, T2, T3>::DeallocateBuckets()
{
    if (m_ppBucketArray == NULL) {
        return;
    }

    if (m_pxAllocator == NULL) {
        delete [] m_ppBucketArray;
    } else {
        m_pxAllocator->DeallocateArray(m_ppBucketArray);
    }

    m_ppBucketArray = NULL;
    m_iNumberOfNodes = 0;
}






// match: 0x00D24790
template <typename T1, typename T2, typename T3>
inline unsigned int Asura_Collection_HashTable<T1, T2, T3>::Hash(typename Asura_Collection_HashTable_Param<T1>::Type xKey) const
{
    return T3()(xKey, m_uLN2BucketsSize) & (m_uBucketsSize - 1);
}
// match: 0x00D248C0
template <typename T1, typename T2, typename T3>
inline unsigned int Asura_Collection_HashTable<T1, T2, T3>::InsertReturningBucket(typename Asura_Collection_HashTable_Param<T1>::Type xKey, typename Asura_Collection_HashTable_Param<T2>::Type xData)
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































// match: 0x00D27080
template <typename T1, typename T2>
inline Asura_CollectionNode_HashTable<T1, T2>::Asura_CollectionNode_HashTable(typename Asura_Collection_HashTable_Param<T1>::Type xKey, typename Asura_Collection_HashTable_Param<T2>::Type xData)
    : m_pxNext(NULL), m_xKeyDataPair(xKey, xData)
{
}

#ifdef ASURA_HASHTABLE_RESTORE_DEBUG_NEW
#undef ASURA_HASHTABLE_RESTORE_DEBUG_NEW
#include "Core/Asura_MemoryManagement_DebugOn.h"
#endif
