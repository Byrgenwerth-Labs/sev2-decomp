#include "UnitTest/Asura_UnitTest.h"
#include "Collections/Asura_Collection_ArrayWrapper.h"
#include "Collections/Asura_Collection_BinaryTree.h"
#include "Collections/Asura_Collection_BitSet.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Asura_Collection_Map.h"
#include "Collections/Asura_Collection_RingBuffer.h"
#include "Collections/Asura_Collection_SortedVector.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Collections/Asura_CollectionHelper_Iteration_DeferredOp.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_GeneralPurposeFunctors.h"
#include "Core/Asura_SortAndSearch.h"
// guess: a test failure with its own message, ending the test (Asura_UnitTest.h has no macro for it).
#define ASURA_UNITTEST_FAIL(message) \
    m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, message)); \
    __debugbreak(); \
    return

const unsigned int g_uTotalNumbers = 20;

// data: 0x01A30798
static const char *g_szInvalidString = "Invalid";
// data: 0x01A307A0
static const char *g_aszNumberStrings[g_uTotalNumbers] = { "Zero", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine",
    "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen" };

// data: 0x019A75F8
const unsigned int g_auNumberHashes[g_uTotalNumbers] = { 3735208, 110182, 115276, 110339486, 3149094, 3143346, 113890, 109330445,
    96505999, 3381426, 114717, 2994410049u, 3433996953u, 1228536567, 565136640, 3434878301u, 2104147644, 2874258535u, 1677195487, 380252812 };
// data: 0x01A307F0
static unsigned int g_auSortedHashIndices[g_uTotalNumbers] = { 1, 6, 10, 2, 5, 4, 9, 0, 8, 7, 3, 19, 14, 13, 18, 16, 17, 11, 12, 15 };
// data: 0x01A30840
static unsigned int g_auSortedStringIndices[g_uTotalNumbers] = { 8, 18, 11, 15, 5, 4, 14, 9, 19, 1, 7, 17, 6, 16, 10, 13, 3, 12, 2, 0 };







// data: 0x01E596C0
const unsigned int g_uInvalidHash = Asura_GetHashID("Invalid");
































































// vtable: 0x019A925C
class CollectionsRingBufferTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    CollectionsRingBufferTest();
protected:
    virtual void PerformTest();
};

// vtable: 0x019A91D4
class CollectionsFlagArrayTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    CollectionsFlagArrayTest();
protected:
    virtual void PerformTest();
};

// vtable: 0x019A91FC
class CollectionsDynamicFlagArrayTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    CollectionsDynamicFlagArrayTest();
protected:
    virtual void PerformTest();
};

// vtable: 0x019A922C
class CollectionsWrapperFlagArrayTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    CollectionsWrapperFlagArrayTest();
protected:
    virtual void PerformTest();
};










template <typename CollectionType, typename KeyType>
class Asura_UnitTestHelper_GetNumberStringIndex {
public:


    // match: 0x01294470
    unsigned int operator()(const unsigned int uIndex) {
        return uIndex;
    }
};

template <typename CollectionType>
class Asura_UnitTestHelper_GetNumberStringIndex<CollectionType, unsigned int> {
public:

    // match: 0x012949F0
    unsigned int operator()(const unsigned int uIndex) {
        if (uIndex < g_uTotalNumbers) {

            const unsigned int uSortedIndex = g_auSortedHashIndices[uIndex];

            return uSortedIndex;

        } else {

            return uIndex;
        }
    }
};

template <typename CollectionType>
class Asura_UnitTestHelper_GetNumberStringIndex<CollectionType, Asura_String> {
public:

    // match: 0x01294710
    unsigned int operator()(const unsigned int uIndex) {
        if (uIndex < g_uTotalNumbers) {

            const unsigned int uSortedIndex = g_auSortedStringIndices[uIndex];

            return uSortedIndex;

        } else {

            return uIndex;
        }
    }
};

template <typename CollectionType, typename KeyType>
class Asura_UnitTestHelper_GetExpectedString {
public:




    // match: 0x0128F0B0
    const char *operator()(const unsigned int uIndex) {
        Asura_UnitTestHelper_GetNumberStringIndex<CollectionType, KeyType> xGetSortedIndex;
        const unsigned int uSortedIndex = xGetSortedIndex(uIndex);
        const char *szString = uSortedIndex < g_uTotalNumbers ? g_aszNumberStrings[uSortedIndex] : g_szInvalidString;

        return szString;
    }
};

template <typename CollectionType, typename KeyType>
class Asura_UnitTestHelper_GetExpectedHash {
public:




    // match: 0x01294A50
    unsigned int operator()(const unsigned int uIndex) {
        Asura_UnitTestHelper_GetNumberStringIndex<CollectionType, KeyType> xGetSortedIndex;
        const unsigned int uSortedIndex = xGetSortedIndex(uIndex);
        const unsigned int uHash = uSortedIndex < g_uTotalNumbers ? g_auNumberHashes[uSortedIndex] : g_uInvalidHash;

        return uHash;
    }
};

template <typename CollectionType, typename KeyType>
class Asura_UnitTestHelper_FindIterator {
public:




    // match: 0x0128ED50
    typename CollectionType::Iterator operator()(CollectionType &xCollection, const unsigned int uIndex) {
        Asura_UnitTestHelper_GetExpectedString<CollectionType, KeyType> xGetExpectedString;
        const char *szString = xGetExpectedString(uIndex);

        return xCollection.FindIterator(Asura_String(szString));
    }
};

template <typename CollectionType>
class Asura_UnitTestHelper_FindIterator<CollectionType, unsigned int> {
public:

    // match: 0x012907D0
    typename CollectionType::Iterator operator()(CollectionType &xCollection, const unsigned int uIndex) {
        Asura_UnitTestHelper_GetExpectedHash<CollectionType, unsigned int> xGetExpectedHash;
        const unsigned int uHash = xGetExpectedHash(uIndex);

        return xCollection.FindIterator(uHash);
    }
};

template <typename CollectionType, typename KeyType>
class Asura_UnitTestHelper_Erase {
public:




    // match: 0x0128EC80
    bool operator()(CollectionType &xCollection, const unsigned int uIndex) {
        Asura_UnitTestHelper_FindIterator<CollectionType, KeyType> xFindIterator;
        typename CollectionType::Iterator xIterator = xFindIterator(xCollection, uIndex);

        return xCollection.Erase(xIterator);
    }
};

template <typename CollectionType, typename KeyType>
class Asura_UnitTestHelper_Insert {
public:




    // match: 0x0128EF80
    bool operator()(CollectionType &xCollection, const unsigned int uIndex) {
        const char *szString = g_aszNumberStrings[uIndex];

        return xCollection.Insert(Asura_String(szString));
    }
};

template <typename CollectionType>
class Asura_UnitTestHelper_Insert<CollectionType, unsigned int> {
public:

    // match: 0x01290B90
    bool operator()(CollectionType &xCollection, const unsigned int uIndex) {
        const unsigned int uHash = g_auNumberHashes[uIndex];
        const char *szString = g_aszNumberStrings[uIndex];

        return xCollection.Insert(uHash, Asura_String(szString));
    }
};

template <typename CollectionType, typename KeyType>
class Asura_UnitTestHelper_InsertReturningIterator {
public:

    // match: 0x0128F020
    typename CollectionType::Iterator operator()(CollectionType &xCollection, const unsigned int uIndex) {
        const char *szString = g_aszNumberStrings[uIndex];

        return xCollection.InsertReturningIterator(Asura_String(szString));
    }
};

template <typename CollectionType>
class Asura_UnitTestHelper_InsertReturningIterator<CollectionType, unsigned int> {
public:

    // match: 0x01290C40
    typename CollectionType::Iterator operator()(CollectionType &xCollection, const unsigned int uIndex) {
        const unsigned int uHash = g_auNumberHashes[uIndex];
        const char *szString = g_aszNumberStrings[uIndex];

        return xCollection.InsertReturningIterator(uHash, Asura_String(szString));
    }
};
// vtable: 0x019A8F70
template <typename CollectionType, typename KeyType>
class Asura_UnitTest_Collection : public Asura_UnitTest_Test {
protected:
    Asura_UnitTestHelper_Erase<CollectionType, KeyType> m_xErase;
    Asura_UnitTestHelper_FindIterator<CollectionType, KeyType> m_xFindIterator;
    Asura_UnitTestHelper_Insert<CollectionType, KeyType> m_xInsert;
    Asura_UnitTestHelper_InsertReturningIterator<CollectionType, KeyType> m_xInsertReturningIterator;
    Asura_UnitTestHelper_GetNumberStringIndex<CollectionType, KeyType> m_xGetNumberStringIndex;
    Asura_UnitTestHelper_GetExpectedHash<CollectionType, KeyType> m_xGetExpectedHash;
    Asura_UnitTestHelper_GetExpectedString<CollectionType, KeyType> m_xGetExpectedString;
private:
    Asura_UnitTest_Collection(const Asura_UnitTest_Collection &);
    Asura_UnitTest_Collection();
protected:



    // match: 0x012DF0E0











    Asura_UnitTest_Collection(const char *szName) : Asura_UnitTest_Test(szName) {}

    void InitialiseEmpty(CollectionType &xCollection);
    void InitialiseFull(CollectionType &xCollection);
    void TestClear(CollectionType &xCollection);
    void TestSerialisation(CollectionType &xCollection, const bool bPreserveOrder);
    void TestReserveSizeAndCapacity(CollectionType &xCollection);
    void TestIterators(CollectionType &xCollection);
    void TestExpectedOrder(CollectionType &xCollection);
    void TestGetFrontAndBack(CollectionType &xCollection);
    void TestErase(CollectionType &xCollection);
    void TestInsert(CollectionType &xCollection);
    void TestInsertReturningIterator(CollectionType &xCollection);
    void TestFind(CollectionType &xCollection);
    void TestPushPop(CollectionType &xCollection);
    void TestAlgorithmSort(CollectionType &xCollection);
    void TestCopy(CollectionType &xCollection);
    void TestUnion();
    void TestIncludes();
    void TestSwap(CollectionType &xCollection);
    void TestTransform();
    template <typename ITERATOR>
    unsigned int FillDataUsingIterator(CollectionType &xCollection, Asura_String *axData, const bool bSort);
    template <typename ITERATOR>
    void TestIterationCoversAllEntries(CollectionType &xCollection);
    template <typename ITERATOR>
    void TestIteratorCatagory(CollectionType &xCollection, Asura_IteratorTag_Forward);
    template <typename ITERATOR>
    void TestIteratorCatagory(CollectionType &xCollection, Asura_IteratorTag_Bidirectional);
    template <typename ITERATOR>
    void TestIteratorCatagory(CollectionType &xCollection, Asura_IteratorTag_RandomAccess);
public:
    typedef Asura_UnitTest_Test PARENT;
private:
    Asura_UnitTest_Collection &operator=(const Asura_UnitTest_Collection &);
};

















// match: 0x01296980
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::InitialiseFull(CollectionType &xCollection) {

    xCollection.Clear();

    for (unsigned int u = 0; u < g_uTotalNumbers; ++u) {

        m_xInsert(xCollection, u);
    }
}




// match: 0x01296920
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::InitialiseEmpty(CollectionType &xCollection) {
    xCollection.Clear();
}






// match: 0x01296D30
template <typename CollectionType, typename KeyType> template <typename ITERATOR>
unsigned int Asura_UnitTest_Collection<CollectionType, KeyType>::FillDataUsingIterator(CollectionType &xCollection, Asura_String *axData, const bool bSort) {
    unsigned int uIndex = 0;


    for (unsigned int u = 0; u < g_uTotalNumbers; ++u) {

        axData[u].MakeBlank();
    }


    for (ITERATOR xIterator(xCollection.GetBegin()); xIterator.IsIterating(); xIterator.Next(), ++uIndex) {

        axData[uIndex] = xIterator.GetData();
    }


    if (bSort) {

        Asura_SortAndSearch::Quicksort<Asura_String>(axData, uIndex, Asura_SortAndSearch::SortAscending<Asura_String>);
    }
    return uIndex;
}




// match: 0x012665E0
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestClear(CollectionType &xCollection) {

    xCollection.Clear();


    ASURA_UNITTEST_CHECK(xCollection.GetSize() == 0);
    ASURA_UNITTEST_CHECK(xCollection.IsEmpty());
}



// match: 0x0126EF90
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestReserveSizeAndCapacity(CollectionType &xCollection) {
    const unsigned int uHalfNumEntries = g_uTotalNumbers / 2;
    CollectionType xNewCollection(uHalfNumEntries);


    ASURA_UNITTEST_CHECK(xNewCollection.GetCapacity() == uHalfNumEntries);
    ASURA_UNITTEST_CHECK(xNewCollection.GetSize() == 0);
    ASURA_UNITTEST_CHECK(xNewCollection.IsEmpty());


    for (unsigned int u = 0; u < uHalfNumEntries; ++u) {

        ASURA_UNITTEST_CHECK(m_xInsert(xNewCollection, u));
    }
    ASURA_UNITTEST_CHECK(xNewCollection.GetSize() == uHalfNumEntries);
    ASURA_UNITTEST_CHECK(xNewCollection.IsFull());


    xNewCollection.Reserve(g_uTotalNumbers);

    ASURA_UNITTEST_CHECK(xNewCollection.GetCapacity() == g_uTotalNumbers);
    ASURA_UNITTEST_CHECK(xNewCollection.GetSize() == uHalfNumEntries);


    for (unsigned int u = uHalfNumEntries; u < g_uTotalNumbers; ++u) {

        ASURA_UNITTEST_CHECK(m_xInsert(xNewCollection, u));
    }
    ASURA_UNITTEST_CHECK(xNewCollection.GetSize() == g_uTotalNumbers);


    xNewCollection.Reserve(uHalfNumEntries);

    ASURA_UNITTEST_CHECK(xNewCollection.GetCapacity() == g_uTotalNumbers);
    ASURA_UNITTEST_CHECK(xNewCollection.GetSize() == g_uTotalNumbers);
    ASURA_UNITTEST_CHECK(xNewCollection.IsFull());


    xCollection.Reserve(g_uTotalNumbers);
}




// match: 0x01296E80
template <typename CollectionType, typename KeyType> template <typename ITERATOR>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestIterationCoversAllEntries(CollectionType &xCollection) {
    Asura_String axData[g_uTotalNumbers];
    const unsigned int uNumEntries = FillDataUsingIterator<ITERATOR>(xCollection, axData, true);


    ASURA_UNITTEST_CHECK(uNumEntries == g_uTotalNumbers);


    for (unsigned int u = 0; u < uNumEntries; ++u) {

        const unsigned int uSortedIndex = g_auSortedStringIndices[u];
        Asura_String xExpectedString(g_aszNumberStrings[uSortedIndex]);
        const Asura_String &xActualString = axData[u];

        ASURA_UNITTEST_CHECK(xExpectedString == xActualString);
    }
}




// match: 0x01266F40
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestIterators(CollectionType &xCollection) {

    {
        CollectionType xNewCollection;

        {
            typename CollectionType::Iterator xIt = xNewCollection.GetBegin();


            ASURA_UNITTEST_CHECK(xIt.IsDone());
            ASURA_UNITTEST_CHECK(!xIt.IsIterating());
            xIt.Next();
        }

        {
            typename CollectionType::Iterator xIt = m_xFindIterator(xNewCollection, 10u);


            ASURA_UNITTEST_CHECK(xIt.IsDone());
            ASURA_UNITTEST_CHECK(!xIt.IsIterating());
            xIt.Next();
        }
    }


    InitialiseFull(xCollection);


    TestIterationCoversAllEntries<typename CollectionType::ConstIterator>(xCollection);
    TestIterationCoversAllEntries<typename CollectionType::Iterator>(xCollection);

    TestIteratorCatagory<typename CollectionType::ConstIterator>(xCollection, typename CollectionType::ConstIterator::CategoryType());
    TestIteratorCatagory<typename CollectionType::Iterator>(xCollection, typename CollectionType::Iterator::CategoryType());
}

// match: 0x012B7E50
template <typename CollectionType, typename KeyType> template <typename ITERATOR>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestIteratorCatagory(CollectionType &xCollection, Asura_IteratorTag_Forward) {








    {

        ITERATOR xBegin(xCollection.GetBegin());
        ITERATOR xEnd(xCollection.GetEnd());


        {
            ITERATOR xIt(xBegin);


            ASURA_UNITTEST_CHECK(xIt == xBegin);
            ASURA_UNITTEST_CHECK(xIt != xEnd);

            ASURA_UNITTEST_CHECK(xIt.IsIterating());
            ASURA_UNITTEST_CHECK(!xIt.IsDone());

            unsigned int uPosition = 0;

            for (; xIt.IsIterating(); ++xIt, ++uPosition) {}


            ASURA_UNITTEST_CHECK(uPosition == xCollection.GetSize());

            ASURA_UNITTEST_CHECK(!xIt.IsIterating());
            ASURA_UNITTEST_CHECK(xIt.IsDone());


            ASURA_UNITTEST_CHECK(xIt != xBegin);
            ASURA_UNITTEST_CHECK(xIt == xEnd);
        }


        {
            ITERATOR xIt(xBegin);

            unsigned int uPosition = 0;

            for (; xIt.IsIterating(); xIt++, ++uPosition) {}


            ASURA_UNITTEST_CHECK(uPosition == xCollection.GetSize());

            ASURA_UNITTEST_CHECK(!xIt.IsIterating());
            ASURA_UNITTEST_CHECK(xIt.IsDone());


            ASURA_UNITTEST_CHECK(xIt != xBegin);
            ASURA_UNITTEST_CHECK(xIt == xEnd);
        }


        {
            ITERATOR xIt(xBegin);

            unsigned int uPosition = 0;

            for (; xIt.IsIterating(); xIt.Next(), ++uPosition) {}


            ASURA_UNITTEST_CHECK(uPosition == xCollection.GetSize());

            ASURA_UNITTEST_CHECK(!xIt.IsIterating());
            ASURA_UNITTEST_CHECK(xIt.IsDone());


            ASURA_UNITTEST_CHECK(xIt != xBegin);
            ASURA_UNITTEST_CHECK(xIt == xEnd);
        }
    }
}

// match: 0x01297460
template <typename CollectionType, typename KeyType> template <typename ITERATOR>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestIteratorCatagory(CollectionType &xCollection, Asura_IteratorTag_Bidirectional) {










    TestIteratorCatagory<ITERATOR>(xCollection, Asura_IteratorTag_Forward());

    {
        ITERATOR xBegin(xCollection.GetBegin());
        ITERATOR xEnd(xCollection.GetEnd());


        {
            ITERATOR xIt(xEnd);

            ASURA_UNITTEST_CHECK(!xIt.IsIterating());

            --xIt;

            ASURA_UNITTEST_CHECK(xIt.IsIterating());

            unsigned int uCount = 0;

            for (; xIt.IsIterating(); --xIt, ++uCount) {}


            ASURA_UNITTEST_CHECK(uCount == xCollection.GetSize());
        }


        {
            ITERATOR xIt(xEnd);

            ASURA_UNITTEST_CHECK(!xIt.IsIterating());

            xIt--;

            ASURA_UNITTEST_CHECK(xIt.IsIterating());

            unsigned int uCount = 0;

            for (; xIt.IsIterating(); xIt--, ++uCount) {}


            ASURA_UNITTEST_CHECK(uCount == xCollection.GetSize());
        }


        {
            ITERATOR xIt(xEnd);

            ASURA_UNITTEST_CHECK(!xIt.IsIterating());

            xIt.Previous();

            ASURA_UNITTEST_CHECK(xIt.IsIterating());

            unsigned int uCount = 0;

            for (; xIt.IsIterating(); xIt.Previous(), ++uCount) {}


            ASURA_UNITTEST_CHECK(uCount == xCollection.GetSize());
        }
    }
}

// match: 0x0129BA00
template <typename CollectionType, typename KeyType> template <typename ITERATOR>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestIteratorCatagory(CollectionType &xCollection, Asura_IteratorTag_RandomAccess) {












    TestIteratorCatagory<ITERATOR>(xCollection, Asura_IteratorTag_Bidirectional());

    ITERATOR xBegin(xCollection.GetBegin());
    ITERATOR xEnd(xCollection.GetEnd());


    ASURA_UNITTEST_CHECK(xEnd - xBegin == static_cast< int >( xCollection.GetSize() ));
    ASURA_UNITTEST_CHECK(xBegin - xEnd == -static_cast< int >( xCollection.GetSize() ));


    {
        for (int iPosition = 0; iPosition < static_cast<int>(xCollection.GetSize()); ++iPosition) {

            ITERATOR xIt(xBegin + iPosition);


            ASURA_UNITTEST_CHECK(xIt.IsIterating());


            ASURA_UNITTEST_CHECK(( xIt - xBegin ) == iPosition);
            ASURA_UNITTEST_CHECK(( xIt - xEnd ) == ( iPosition - static_cast< int >( xCollection.GetSize() ) ));
        }
    }


    {
        for (int iPosition = 0; iPosition < static_cast<int>(xCollection.GetSize()); ++iPosition) {

            ITERATOR xIt(xEnd - (xCollection.GetSize() - iPosition));


            ASURA_UNITTEST_CHECK(xIt.IsIterating());


            ASURA_UNITTEST_CHECK(( xIt - xBegin ) == iPosition);
            ASURA_UNITTEST_CHECK(( xIt - xEnd ) == ( iPosition - static_cast< int >( xCollection.GetSize() ) ));
        }
    }


    {
        for (int iPosition = 0; iPosition < static_cast<int>(xCollection.GetSize()); ++iPosition) {

            ITERATOR xIt(xBegin);

            xIt += iPosition;


            ASURA_UNITTEST_CHECK(xIt.IsIterating());


            ASURA_UNITTEST_CHECK(( xIt - xBegin ) == iPosition);
            ASURA_UNITTEST_CHECK(( xIt - xEnd ) == ( iPosition - static_cast< int >( xCollection.GetSize() ) ));
        }
    }


    {
        for (int iPosition = 0; iPosition < static_cast<int>(xCollection.GetSize()); ++iPosition) {

            ITERATOR xIt(xEnd);

            xIt -= (xCollection.GetSize() - iPosition);


            ASURA_UNITTEST_CHECK(xIt.IsIterating());


            ASURA_UNITTEST_CHECK(( xIt - xBegin ) == iPosition);
            ASURA_UNITTEST_CHECK(( xIt - xEnd ) == ( iPosition - static_cast< int >( xCollection.GetSize() ) ));
        }
    }
}
// vtable: 0x019A8F7C
class CollectionsLinkedList_DeferredOpTest : public Asura_UnitTest_Collection<Asura_UnsortedCollectionAdapter_DeferredOp<Asura_Collection_LinkedList<Asura_String> >, void> {
    typedef Asura_UnitTest_Collection<Asura_UnsortedCollectionAdapter_DeferredOp<Asura_Collection_LinkedList<Asura_String> >, void> PARENT;
public:
    CollectionsLinkedList_DeferredOpTest();
protected:
    virtual void PerformTest();
};

// vtable: 0x019A8FF0
class CollectionsVector_DeferredOpTest : public Asura_UnitTest_Collection<Asura_UnsortedCollectionAdapter_DeferredOp<Asura_Collection_Vector<Asura_String> >, void> {
    typedef Asura_UnitTest_Collection<Asura_UnsortedCollectionAdapter_DeferredOp<Asura_Collection_Vector<Asura_String> >, void> PARENT;
public:
    CollectionsVector_DeferredOpTest();
protected:
    virtual void PerformTest();
};

// vtable: 0x019A90FC
class CollectionsBinaryTree_DeferredOpTest : public Asura_UnitTest_Collection<Asura_SortedCollectionAdapter_DeferredOp<Asura_Collection_BinaryTree<unsigned int, Asura_String, Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >, unsigned int> {
    typedef Asura_UnitTest_Collection<Asura_SortedCollectionAdapter_DeferredOp<Asura_Collection_BinaryTree<unsigned int, Asura_String, Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >, unsigned int> PARENT;
public:
    CollectionsBinaryTree_DeferredOpTest();
protected:
    virtual void PerformTest();
};

// vtable: 0x019A9174
class CollectionsHashTable_DeferredOpTest : public Asura_UnitTest_Collection<Asura_Collection_HashTable<unsigned int, Asura_String, Asura_Default_Hash<unsigned int> >, unsigned int> {
    typedef Asura_UnitTest_Collection<Asura_Collection_HashTable<unsigned int, Asura_String, Asura_Default_Hash<unsigned int> >, unsigned int> PARENT;
public:
    CollectionsHashTable_DeferredOpTest();
protected:
    virtual void PerformTest();
};

// match: 0x01267330
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestGetFrontAndBack(CollectionType &xCollection) {

    InitialiseFull(xCollection);

    {
        const Asura_String *pxFront = xCollection.GetFront();
        const Asura_String *pxBack = xCollection.GetBack();

        ASURA_UNITTEST_CHECK(pxFront != NULL);
        if (pxFront != NULL) {

            const char *szFront = m_xGetExpectedString(0);

            ASURA_UNITTEST_CHECK(*pxFront == szFront);
        }

        ASURA_UNITTEST_CHECK(pxBack != NULL);
        if (pxBack != NULL) {

            const char *szBack = m_xGetExpectedString(g_uTotalNumbers - 1);

            ASURA_UNITTEST_CHECK(*pxBack == szBack);
        }
    }
}



// match: 0x012676D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestErase(CollectionType &xCollection) {
    const unsigned int uNumToErase = 5;
    unsigned int auIndicesToErase[uNumToErase];


    InitialiseFull(xCollection);


    {
        for (unsigned int u = 0; u < uNumToErase;) {

            const unsigned int uIndex = Asura_Random::GetIntU(0, g_uTotalNumbers - 1);
            bool bAddIndex = true;


            for (unsigned int v = 0; bAddIndex && v < u; ++v) {

                if (auIndicesToErase[v] == uIndex) {

                    bAddIndex = false;
                }
            }


            if (bAddIndex) {

                const bool bErased = m_xErase(xCollection, uIndex);

                ASURA_UNITTEST_CHECK(bErased);
                auIndicesToErase[u] = uIndex;
                ++u;
            }
        }
    }


    {
        for (unsigned int u = 0; u < g_uTotalNumbers; ++u) {

            bool bCheckThisIndex = true;


            for (unsigned int v = 0; bCheckThisIndex && v < uNumToErase; ++v) {

                if (u == auIndicesToErase[v]) {

                    bCheckThisIndex = false;
                }
            }


            if (bCheckThisIndex) {

                typename CollectionType::ConstIterator xIterator(m_xFindIterator(xCollection, u));

                ASURA_UNITTEST_CHECK(xIterator.IsValid());
            }
        }
    }


    {
        const bool bErased = m_xErase(xCollection, g_uTotalNumbers);

        ASURA_UNITTEST_CHECK(!bErased);
    }
}




// match: 0x01267B10
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestInsert(CollectionType &xCollection) {

    InitialiseEmpty(xCollection);


    for (unsigned int u = 0; u < g_uTotalNumbers; ++u) {

        ASURA_UNITTEST_CHECK(m_xInsert(xCollection, u));
    }


    for (unsigned int u = 0; u < g_uTotalNumbers; ++u) {

        typename CollectionType::ConstIterator xIterator(m_xFindIterator(xCollection, u));

        ASURA_UNITTEST_CHECK(xIterator.IsValid());
    }
}




// match: 0x01267D80
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestInsertReturningIterator(CollectionType &xCollection) {

    InitialiseEmpty(xCollection);


    for (unsigned int u = 0; u < g_uTotalNumbers; ++u) {

        typename CollectionType::ConstIterator xIterator(m_xInsertReturningIterator(xCollection, u));

        ASURA_UNITTEST_CHECK(xIterator.IsValid());
    }


    for (unsigned int u = 0; u < g_uTotalNumbers; ++u) {

        typename CollectionType::ConstIterator xIterator(m_xFindIterator(xCollection, u));

        ASURA_UNITTEST_CHECK(xIterator.IsValid());
    }
}




// match: 0x01268020
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestFind(CollectionType &xCollection) {

    InitialiseFull(xCollection);


    {
        const unsigned int uIndex = 0;
        typename CollectionType::Iterator xIterator = m_xFindIterator(xCollection, uIndex);
        const Asura_String &xData = xIterator.GetData();
        const char *szString = m_xGetExpectedString(uIndex);

        ASURA_UNITTEST_CHECK(xIterator.IsIterating());
        ASURA_UNITTEST_CHECK(xData == szString);
    }


    {
        const unsigned int uIndex = g_uTotalNumbers - 1;
        typename CollectionType::Iterator xIterator = m_xFindIterator(xCollection, uIndex);
        const Asura_String &xData = xIterator.GetData();
        const char *szString = m_xGetExpectedString(uIndex);

        ASURA_UNITTEST_CHECK(xIterator.IsIterating());
        ASURA_UNITTEST_CHECK(xData == szString);
    }


    for (unsigned int u = 0; u < g_uTotalNumbers; ++u) {

        const unsigned int uIndex = Asura_Random::GetIntU(0, g_uTotalNumbers - 1);
        typename CollectionType::Iterator xIterator = m_xFindIterator(xCollection, uIndex);
        const Asura_String &xData = xIterator.GetData();
        const char *szString = m_xGetExpectedString(uIndex);

        ASURA_UNITTEST_CHECK(xIterator.IsIterating());
        ASURA_UNITTEST_CHECK(xData == szString);
    }


    {
        const unsigned int uIndex = g_uTotalNumbers;
        typename CollectionType::Iterator xIterator = m_xFindIterator(xCollection, uIndex);

        ASURA_UNITTEST_CHECK(xIterator.IsDone());
    }
}




// match: 0x012686F0
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestPushPop(CollectionType &xCollection) {
    const unsigned int uHalfTotalNumbers = g_uTotalNumbers / 2;


    InitialiseEmpty(xCollection);


    for (int i = uHalfTotalNumbers - 1; i > -1; --i) {

        ASURA_UNITTEST_CHECK(xCollection.PushFront(Asura_String(g_aszNumberStrings[i])));
    }
    for (unsigned int u = uHalfTotalNumbers; u < g_uTotalNumbers; ++u) {

        ASURA_UNITTEST_CHECK(xCollection.PushBack(Asura_String(g_aszNumberStrings[u])));
    }
    ASURA_UNITTEST_CHECK(xCollection.GetSize() == g_uTotalNumbers);


    unsigned int u = 0;
    for (typename CollectionType::ConstIterator xIt(xCollection.GetBegin()); xIt.IsIterating(); xIt.Next()) {

        const Asura_String &xData = xIt.GetData();
        const char *szString = m_xGetExpectedString(u);

        ASURA_UNITTEST_CHECK(xData == szString);
        ASURA_UNITTEST_CHECK(xCollection.FindIterator(xData).GetData() == xData);
        ++u;
    }
}





// match: 0x01266780
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestSerialisation(CollectionType &xCollection, const bool bPreserveOrder) {

    xCollection.Clear();

    CollectionType xNewCollection(xCollection);
    unsigned char ucBuffer[1024];
    Asura_Chunk_Memory_Stream xWriteStream(1024, ucBuffer);
    Asura_Chunk_Memory_Stream xReadStream(1024, ucBuffer);


    InitialiseFull(xCollection);





    Asura_CollectionHelper_Serialisation::WriteToChunkStream(xCollection, xWriteStream);
    Asura_CollectionHelper_Serialisation::ReadFromChunkStream(xNewCollection, xReadStream);

    ASURA_UNITTEST_CHECK(xCollection.GetSize() == xNewCollection.GetSize());


    if (bPreserveOrder) {

        typename CollectionType::ConstIterator xIterator(xCollection.GetBegin());
        typename CollectionType::ConstIterator xNewIterator(xNewCollection.GetBegin());

        while (xIterator.IsIterating() && xNewIterator.IsIterating()) {

            ASURA_UNITTEST_CHECK(xIterator.GetData() == xNewIterator.GetData());

            xIterator.Next();
            xNewIterator.Next();
        }

        ASURA_UNITTEST_CHECK(xIterator.IsDone() == xNewIterator.IsDone());

    } else {

        Asura_String axDataWritten[g_uTotalNumbers];
        Asura_String axDataRead[g_uTotalNumbers];
        const unsigned int uNumItemsWritten = FillDataUsingIterator<typename CollectionType::ConstIterator>(xCollection, axDataWritten, true);
        const unsigned int uNumItemsRead = FillDataUsingIterator<typename CollectionType::ConstIterator>(xCollection, axDataRead, true); // BUG: the original reads xCollection again, not xNewCollection


        if (uNumItemsWritten == uNumItemsRead) {


            for (unsigned int u = 0; u < uNumItemsWritten; ++u) {

                ASURA_UNITTEST_CHECK(axDataWritten[u] == axDataRead[u]);
            }

        } else {

            ASURA_UNITTEST_FAIL("Mismatch between data written and that read back in during collection unit-test");
        }
    }
}














// match: 0x01268C40
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestAlgorithmSort(CollectionType &xCollection) {
    unsigned int uIndex = 0;


    InitialiseFull(xCollection);


    Asura_CollectionHelper_Algorithms::Sort(xCollection.GetBegin(), xCollection.GetEnd());


    for (typename CollectionType::Iterator xIterator(xCollection.GetBegin()); xIterator.IsIterating(); xIterator.Next()) {

        const unsigned int uStringIndex = g_auSortedStringIndices[uIndex++];

        ASURA_UNITTEST_CHECK(xIterator.GetData() == g_aszNumberStrings[uStringIndex]);
    }
}




// match: 0x01268E20
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestCopy(CollectionType &xCollection) {

    InitialiseFull(xCollection);


    {
        CollectionType xCopiedCollection(xCollection);
        typename CollectionType::ConstIterator xIterator(xCollection.GetBegin());
        typename CollectionType::ConstIterator xCopiedIterator(xCopiedCollection.GetBegin());


        ASURA_UNITTEST_CHECK(xCopiedCollection.GetSize() == xCollection.GetSize());

        while (xIterator.IsIterating() && xCopiedIterator.IsIterating()) {

            ASURA_UNITTEST_CHECK(xCopiedIterator.GetData() == xIterator.GetData());

            xIterator.Next();
            xCopiedIterator.Next();
        }
    }


    {
        CollectionType xCopiedCollection;


        xCopiedCollection = xCollection;


        ASURA_UNITTEST_CHECK(xCopiedCollection.GetSize() == xCollection.GetSize());

        {
            typename CollectionType::ConstIterator xIterator(xCollection.GetBegin());
            typename CollectionType::ConstIterator xCopiedIterator(xCopiedCollection.GetBegin());

            while (xIterator.IsIterating() && xCopiedIterator.IsIterating()) {

                ASURA_UNITTEST_CHECK(xCopiedIterator.GetData() == xIterator.GetData());

                xIterator.Next();
                xCopiedIterator.Next();
            }
        }
    }
}

// match: 0x01271CC0
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestUnion() {
    {
        int aiInt1[] = { 1, 3, 5, 7, 9, 11 };
        int aiInt2[] = { 1, 1, 2, 3, 5, 8, 13 };
        int aiIntRes[] = { 1, 1, 2, 3, 5, 7, 8, 9, 11, 13 };

        const int iNumInt1 = 6;
        const int iNumInt2 = 7;
        const int iNumIntRes = 10;

        Asura_Collection_Vector<int> xIntCol1(iNumInt1);
        for (int i = 0; i < iNumInt1; ++i) {

            xIntCol1.Insert(aiInt1[i]);
        }
        Asura_Collection_Vector<int> xIntCol2(iNumInt2);
        for (int i = 0; i < iNumInt2; ++i) {

            xIntCol2.Insert(aiInt2[i]);
        }
        Asura_Collection_Vector<int> xIntExpRes(iNumIntRes);
        for (int i = 0; i < iNumIntRes; ++i) {

            xIntExpRes.Insert(aiIntRes[i]);
        }
        Asura_Collection_Vector<int> xIntRes(iNumIntRes);





        Asura_CollectionHelper_Algorithms::Union_Sorted(xIntCol1.GetBegin(), xIntCol1.GetEnd(), xIntCol2.GetBegin(), xIntCol2.GetEnd(), xIntRes);

        ASURA_UNITTEST_CHECK(xIntExpRes.GetSize() == xIntRes.GetSize() &&
            Asura_CollectionHelper_Algorithms::Equal(
            xIntExpRes.GetBegin(), xIntExpRes.GetEnd(), xIntRes.GetBegin()
            ));
    }

    const char *acChar1[] = { "a", "b", "B", "B", "f", "H" };
    const char *acChar2[] = { "A", "B", "b", "C", "D", "F", "F", "h", "h" };
    const char *acCharRes[] = { "a", "b", "B", "B", "C", "D", "f", "F", "H", "h" };

    const char iNumChar1 = 6;
    const char iNumChar2 = 9;
    const char iNumCharRes = 10;

    Asura_Collection_Vector<const char *> xCharCol1(iNumChar1);
    for (int i = 0; i < iNumChar1; ++i) {

        xCharCol1.Insert(acChar1[i]);
    }
    Asura_Collection_Vector<const char *> xCharCol2(iNumChar2);
    for (int i = 0; i < iNumChar2; ++i) {

        xCharCol2.Insert(acChar2[i]);
    }
    Asura_Collection_Vector<const char *> xCharExpRes(iNumCharRes);
    for (int i = 0; i < iNumCharRes; ++i) {

        xCharExpRes.Insert(acCharRes[i]);
    }
    Asura_Collection_Vector<const char *> xCharRes(iNumCharRes);





    Asura_GeneralPurposeFunctors::String_Equal<const char *, false> xCmp;
    Asura_CollectionHelper_Algorithms::Union_Sorted(xCharCol1.GetBegin(), xCharCol1.GetEnd(), xCharCol2.GetBegin(), xCharCol2.GetEnd(), xCharRes, Asura_GeneralPurposeFunctors::String_LessThan<const char *, true>());


    ASURA_UNITTEST_CHECK(
        xCharExpRes.GetSize() == xCharRes.GetSize() &&
        Asura_CollectionHelper_Algorithms::Equal(
        xCharExpRes.GetBegin(), xCharExpRes.GetEnd(), xCharRes.GetBegin(), xCmp
        ));
}

// match: 0x012726E0
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestIncludes() {
    int aiInt1[] = { 1, 3, 5, 7, 9, 11 };
    int aiInt2[] = { 1, 1, 2, 3, 3, 5, 8, 13 };
    int aiInt3[] = { 1, 3, 3 };
    int aiInt4[] = { 5, 7, 9 };
    int aiInt5[] = { 5, 7, 19 };
    int aiInt6[] = { 2, 3, 8 };

    const int iNumInt1 = 6;
    const int iNumInt2 = 8;
    const int iNumInt3 = 3;
    const int iNumInt4 = 3;
    const int iNumInt5 = 3;
    const int iNumInt6 = 3;

    Asura_Collection_Vector<int> xIntCol1(iNumInt1);
    for (int i = 0; i < iNumInt1; ++i) {

        xIntCol1.Insert(aiInt1[i]);
    }
    Asura_Collection_Vector<int> xIntCol2(iNumInt2);
    for (int i = 0; i < iNumInt2; ++i) {

        xIntCol2.Insert(aiInt2[i]);
    }
    Asura_Collection_Vector<int> xIntCol3(iNumInt3);
    for (int i = 0; i < iNumInt3; ++i) {

        xIntCol3.Insert(aiInt3[i]);
    }
    Asura_Collection_Vector<int> xIntCol4(iNumInt4);
    for (int i = 0; i < iNumInt4; ++i) {

        xIntCol4.Insert(aiInt4[i]);
    }
    Asura_Collection_Vector<int> xIntCol5(iNumInt5);
    for (int i = 0; i < iNumInt5; ++i) {

        xIntCol5.Insert(aiInt5[i]);
    }
    Asura_Collection_Vector<int> xIntCol6(iNumInt6);
    for (int i = 0; i < iNumInt6; ++i) {

        xIntCol6.Insert(aiInt6[i]);
    }

    ASURA_UNITTEST_CHECK(Asura_CollectionHelper_Algorithms::Includes_Sorted(
        xIntCol1.GetBegin(), xIntCol1.GetEnd(), xIntCol3.GetBegin(), xIntCol3.GetEnd()
        ) == false);

    ASURA_UNITTEST_CHECK(Asura_CollectionHelper_Algorithms::Includes_Sorted(
        xIntCol2.GetBegin(), xIntCol2.GetEnd(), xIntCol3.GetBegin(), xIntCol3.GetEnd()
        ) == true);

    ASURA_UNITTEST_CHECK(Asura_CollectionHelper_Algorithms::Includes_Sorted(
        xIntCol1.GetBegin(), xIntCol1.GetEnd(), xIntCol4.GetBegin(), xIntCol4.GetEnd()
        ) == true);

    ASURA_UNITTEST_CHECK(Asura_CollectionHelper_Algorithms::Includes_Sorted(
        xIntCol2.GetBegin(), xIntCol2.GetEnd(), xIntCol4.GetBegin(), xIntCol4.GetEnd()
        ) == false);

    ASURA_UNITTEST_CHECK(Asura_CollectionHelper_Algorithms::Includes_Sorted(
        xIntCol1.GetBegin(), xIntCol1.GetEnd(), xIntCol5.GetBegin(), xIntCol5.GetEnd()
        ) == false);

    ASURA_UNITTEST_CHECK(Asura_CollectionHelper_Algorithms::Includes_Sorted(
        xIntCol2.GetBegin(), xIntCol2.GetEnd(), xIntCol5.GetBegin(), xIntCol5.GetEnd()
        ) == false);

    ASURA_UNITTEST_CHECK(Asura_CollectionHelper_Algorithms::Includes_Sorted(
        xIntCol1.GetBegin(), xIntCol1.GetEnd(), xIntCol6.GetBegin(), xIntCol6.GetEnd()
        ) == false);

    ASURA_UNITTEST_CHECK(Asura_CollectionHelper_Algorithms::Includes_Sorted(
        xIntCol2.GetBegin(), xIntCol2.GetEnd(), xIntCol6.GetBegin(), xIntCol6.GetEnd()
        ) == true);
}
// match: 0x01245FF0
int AddOne(int i) { return i + 1; }

// match: 0x01269390
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestSwap(CollectionType &xCollection) {

    InitialiseFull(xCollection);


    {
        typename CollectionType::Iterator xItrA = xCollection.GetBegin();
        typename CollectionType::Iterator xItrB = xCollection.GetBegin();
        ++xItrB;

        Asura_String xDataA = xItrA.GetData();
        Asura_String xDataB = xItrB.GetData();

        typename CollectionType::Iterator xItrACopy(xItrA);
        typename CollectionType::Iterator xItrBCopy(xItrB);

        Asura_String xDataACopy = xDataA;
        Asura_String xDataBCopy = xDataB;

        ASURA_UNITTEST_CHECK(xItrACopy == xItrA);
        ASURA_UNITTEST_CHECK(xItrBCopy == xItrB);

        ASURA_UNITTEST_CHECK(xDataACopy == xDataA);
        ASURA_UNITTEST_CHECK(xDataBCopy == xDataB);

        Asura_Maths::Swap(xItrACopy, xItrBCopy);


        ASURA_UNITTEST_CHECK(xItrACopy == xItrB);
        ASURA_UNITTEST_CHECK(xItrBCopy == xItrA);


        ASURA_UNITTEST_CHECK(xDataACopy == xDataA);
        ASURA_UNITTEST_CHECK(xDataBCopy == xDataB);

    }


    {
        typename CollectionType::Iterator xItrA = xCollection.GetBegin();
        typename CollectionType::Iterator xItrB = xCollection.GetBegin();
        ++xItrB;

        Asura_String xDataA = xItrA.GetData();
        Asura_String xDataB = xItrB.GetData();

        typename CollectionType::Iterator xItrACopy(xItrA);
        typename CollectionType::Iterator xItrBCopy(xItrB);

        ASURA_UNITTEST_CHECK(xItrACopy == xItrA);
        ASURA_UNITTEST_CHECK(xItrBCopy == xItrB);

        Asura_Maths::Swap(xItrACopy.GetData(), xItrBCopy.GetData());


        ASURA_UNITTEST_CHECK(xItrACopy == xItrA);
        ASURA_UNITTEST_CHECK(xItrBCopy == xItrB);


        ASURA_UNITTEST_CHECK(xItrACopy.GetData() == xDataB);
        ASURA_UNITTEST_CHECK(xItrBCopy.GetData() == xDataA);

    }


    {
        typename CollectionType::Iterator xItrA = xCollection.GetBegin();
        typename CollectionType::Iterator xItrB = xCollection.GetBegin();
        ++xItrB;

        Asura_String xDataA = xItrA.GetData();
        Asura_String xDataB = xItrB.GetData();

        typename CollectionType::Iterator xItrACopy(xItrA);
        typename CollectionType::Iterator xItrBCopy(xItrB);

        ASURA_UNITTEST_CHECK(xItrACopy == xItrA);
        ASURA_UNITTEST_CHECK(xItrBCopy == xItrB);

        Asura_CollectionHelper_Algorithms::SwapIteratorData(xItrACopy, xItrBCopy);


        ASURA_UNITTEST_CHECK(xItrACopy == xItrA);
        ASURA_UNITTEST_CHECK(xItrBCopy == xItrB);


        ASURA_UNITTEST_CHECK(xItrACopy.GetData() == xDataB);
        ASURA_UNITTEST_CHECK(xItrBCopy.GetData() == xDataA);
    }
}

// match: 0x01274710
template <typename CollectionType, typename KeyType>
void Asura_UnitTest_Collection<CollectionType, KeyType>::TestTransform() {
    int aiInts[] = { 1, 3, 5, 7, 9, 11 };
    const int iNumInts = 6;

    Asura_Collection_Vector<int> xInput(iNumInts);
    Asura_Collection_Vector<int> xExpectedOutput(iNumInts);
    for (int i = 0; i < iNumInts; ++i) {

        xInput.Insert(aiInts[i]);
        xExpectedOutput.Insert(aiInts[i] + 1);
    }
    Asura_Collection_Vector<int> xOutput(iNumInts);

    Asura_CollectionHelper_Algorithms::Transform(xInput.GetBegin(), xInput.GetEnd(), xOutput, AddOne);
    ASURA_UNITTEST_CHECK(xExpectedOutput.GetSize() == xOutput.GetSize() && Asura_CollectionHelper_Algorithms::Equal(
        xExpectedOutput.GetBegin(), xExpectedOutput.GetEnd(), xOutput.GetBegin()
        )
        );
}

// vtable: 0x019A8F48
class CollectionsLinkedListTest : public Asura_UnitTest_Collection<Asura_Collection_LinkedList<Asura_String>, void> {
    typedef Asura_UnitTest_Collection<Asura_Collection_LinkedList<Asura_String>, void> PARENT;
public:
    CollectionsLinkedListTest();
protected:
    virtual void PerformTest();
};

// match: 0x01246030
void CollectionsLinkedListTest::PerformTest() {
    Asura_Collection_LinkedList<Asura_String> xCollection;


    TestClear(xCollection);
    TestInsert(xCollection);
    TestInsertReturningIterator(xCollection);
    TestIterators(xCollection);
    TestErase(xCollection);
    TestFind(xCollection);
    TestCopy(xCollection);


    TestSerialisation(xCollection, true);


    TestGetFrontAndBack(xCollection);


    TestPushPop(xCollection);


    TestSwap(xCollection);


    TestAlgorithmSort(xCollection);


    {
        static const unsigned int uCAPACITY = 20;
        Asura_Mempool xMempool(sizeof(Asura_CollectionNode_DoublyLinkedList<unsigned int>), uCAPACITY);
        Asura_CollectionHelper_AllocationMemPool xMempoolHelper(xMempool);
        Asura_Collection_LinkedList<unsigned int> xMTList(&xMempoolHelper);


        for (unsigned int u = 0; u < uCAPACITY; ++u) {

            ASURA_UNITTEST_CHECK(xMTList.PushBack(Asura_Random::GetIntU()));
        }
        ASURA_UNITTEST_CHECK(xMTList.GetSize() == uCAPACITY);


        ASURA_UNITTEST_CHECK(!xMTList.PushBack(Asura_Random::GetIntU()));
    }

}




// match: 0x01246480
void CollectionsLinkedList_DeferredOpTest::PerformTest() {
    Asura_UnsortedCollectionAdapter_DeferredOp<Asura_Collection_LinkedList<Asura_String> > xCollection;


    TestClear(xCollection);
    TestInsert(xCollection);
    TestIterators(xCollection);
    TestErase(xCollection);
    TestFind(xCollection);
    TestCopy(xCollection);


    TestSerialisation(xCollection, true);


    TestGetFrontAndBack(xCollection);


    TestSwap(xCollection);


    TestPushPop(xCollection);





    {
        static const unsigned int uCAPACITY = 20;
        Asura_Mempool xMempool(sizeof(Asura_CollectionNode_DoublyLinkedList<unsigned int>), uCAPACITY);
        Asura_CollectionHelper_AllocationMemPool xMempoolHelper(xMempool);
        Asura_Collection_LinkedList<unsigned int> xMTList(&xMempoolHelper);


        for (unsigned int u = 0; u < uCAPACITY; ++u) {

            ASURA_UNITTEST_CHECK(xMTList.PushBack(Asura_Random::GetIntU()));
        }
        ASURA_UNITTEST_CHECK(xMTList.GetSize() == uCAPACITY);


        ASURA_UNITTEST_CHECK(!xMTList.PushBack(Asura_Random::GetIntU()));
    }

}
// vtable: 0x019A8FC0
class CollectionsVectorTest : public Asura_UnitTest_Collection<Asura_Collection_Vector<Asura_String>, void> {
    typedef Asura_UnitTest_Collection<Asura_Collection_Vector<Asura_String>, void> PARENT;
public:
    CollectionsVectorTest();
protected:
    virtual void PerformTest();
};



// match: 0x01246960
void CollectionsVectorTest::PerformTest() {
    Asura_Collection_Vector<Asura_String> xCollection;


    TestReserveSizeAndCapacity(xCollection);
    TestGetFrontAndBack(xCollection);





    TestClear(xCollection);
    TestInsert(xCollection);
    TestInsertReturningIterator(xCollection);
    TestIterators(xCollection);
    TestErase(xCollection);
    TestFind(xCollection);
    TestCopy(xCollection);


    TestSerialisation(xCollection, true);


    TestSwap(xCollection);


    TestPushPop(xCollection);

    TestUnion();
    TestIncludes();
    TestTransform();

    TestSwap(xCollection);


    TestAlgorithmSort(xCollection);
}




// match: 0x01246AF0
void CollectionsVector_DeferredOpTest::PerformTest() {
    Asura_UnsortedCollectionAdapter_DeferredOp<Asura_Collection_Vector<Asura_String> > xCollection;


    TestReserveSizeAndCapacity(xCollection);
    TestGetFrontAndBack(xCollection);





    TestClear(xCollection);
    TestInsert(xCollection);
    TestIterators(xCollection);
    TestErase(xCollection);
    TestFind(xCollection);
    TestCopy(xCollection);


    TestSerialisation(xCollection, true);


    TestSwap(xCollection);


    TestPushPop(xCollection);



}
// vtable: 0x019A9030
class CollectionsSortedVectorTest : public Asura_UnitTest_Collection<Asura_Collection_SortedVector<Asura_String, Asura_String, Asura_GeneralPurposeFunctors::LessThan<Asura_String> >, Asura_String> {
    typedef Asura_UnitTest_Collection<Asura_Collection_SortedVector<Asura_String, Asura_String, Asura_GeneralPurposeFunctors::LessThan<Asura_String> >, Asura_String> PARENT;
public:
    CollectionsSortedVectorTest();
protected:
    virtual void PerformTest();
};



// match: 0x01246CE0
void CollectionsSortedVectorTest::PerformTest() {
    Asura_Collection_SortedVector<Asura_String, Asura_String, Asura_GeneralPurposeFunctors::LessThan<Asura_String> > xCollection;





    TestReserveSizeAndCapacity(xCollection);
    TestGetFrontAndBack(xCollection);





    TestClear(xCollection);
    TestInsert(xCollection);
    TestInsertReturningIterator(xCollection);
    TestIterators(xCollection);
    TestErase(xCollection);
    TestFind(xCollection);
    TestCopy(xCollection);


    TestSerialisation(xCollection, false);


}
// vtable: 0x019A9068
class CollectionsMultiMapTest : public Asura_UnitTest_Collection<Asura_Collection_MultiMap<unsigned int, Asura_String>, unsigned int> {
    typedef Asura_UnitTest_Collection<Asura_Collection_MultiMap<unsigned int, Asura_String>, unsigned int> PARENT;
public:
    CollectionsMultiMapTest();
protected:
    virtual void PerformTest();
};



// match: 0x01246E80
void CollectionsMultiMapTest::PerformTest() {
    Asura_Collection_MultiMap<unsigned int, Asura_String> xCollection;


    TestReserveSizeAndCapacity(xCollection);
    TestGetFrontAndBack(xCollection);





    TestClear(xCollection);
    TestInsert(xCollection);
    TestInsertReturningIterator(xCollection);
    TestIterators(xCollection);
    TestErase(xCollection);
    TestFind(xCollection);
    TestCopy(xCollection);


    TestSerialisation(xCollection, false);


}

// vtable: 0x019A909C
class CollectionsMapTest : public Asura_UnitTest_Collection<Asura_Collection_Map<unsigned int, Asura_String>, unsigned int> {
    typedef Asura_UnitTest_Collection<Asura_Collection_Map<unsigned int, Asura_String>, unsigned int> PARENT;
public:
    CollectionsMapTest();
protected:
    virtual void PerformTest();
};































// match: 0x01247080
void CollectionsMapTest::PerformTest() {
    Asura_Collection_Map<unsigned int, Asura_String> xCollection;


    TestReserveSizeAndCapacity(xCollection);
    TestGetFrontAndBack(xCollection);





    TestClear(xCollection);
    TestInsert(xCollection);
    TestInsertReturningIterator(xCollection);
    TestIterators(xCollection);
    TestErase(xCollection);
    TestFind(xCollection);
    TestCopy(xCollection);


    TestSerialisation(xCollection, false);


}

// vtable: 0x019A90C8
class CollectionsBinaryTreeTest : public Asura_UnitTest_Collection<Asura_Collection_BinaryTree<unsigned int, Asura_String, Asura_GeneralPurposeFunctors::LessThan<unsigned int> >, unsigned int> {
    typedef Asura_UnitTest_Collection<Asura_Collection_BinaryTree<unsigned int, Asura_String, Asura_GeneralPurposeFunctors::LessThan<unsigned int> >, unsigned int> PARENT;
public:
    CollectionsBinaryTreeTest();
protected:
    virtual void PerformTest();
};































// match: 0x01247220
void CollectionsBinaryTreeTest::PerformTest() {
    Asura_Collection_BinaryTree<unsigned int, Asura_String, Asura_GeneralPurposeFunctors::LessThan<unsigned int> > xCollection;


    TestClear(xCollection);
    TestInsert(xCollection);
    TestInsertReturningIterator(xCollection);
    TestIterators(xCollection);
    TestErase(xCollection);
    TestFind(xCollection);
    TestCopy(xCollection);


    TestSerialisation(xCollection, false);


}




// match: 0x01247340
void CollectionsBinaryTree_DeferredOpTest::PerformTest() {
    Asura_SortedCollectionAdapter_DeferredOp<Asura_Collection_BinaryTree<unsigned int, Asura_String, Asura_GeneralPurposeFunctors::LessThan<unsigned int> > > xCollection;


    TestClear(xCollection);
    TestInsert(xCollection);
    TestIterators(xCollection);
    TestErase(xCollection);
    TestFind(xCollection);
    TestCopy(xCollection);


    TestSerialisation(xCollection, false);


}
// vtable: 0x019A9140
class CollectionsHashTableTest : public Asura_UnitTest_Collection<Asura_Collection_HashTable<unsigned int, Asura_String, Asura_Default_Hash<unsigned int> >, unsigned int> {
    typedef Asura_UnitTest_Collection<Asura_Collection_HashTable<unsigned int, Asura_String, Asura_Default_Hash<unsigned int> >, unsigned int> PARENT;
public:
    CollectionsHashTableTest();
protected:
    virtual void PerformTest();
};

// match: 0x01247500
void CollectionsHashTableTest::PerformTest() {
    Asura_Collection_HashTable<unsigned int, Asura_String, Asura_Default_Hash<unsigned int> > xCollection(256);


    TestClear(xCollection);
    TestInsert(xCollection);
    TestInsertReturningIterator(xCollection);
    TestIterators(xCollection);
    TestErase(xCollection);
    TestFind(xCollection);
    TestCopy(xCollection);


    TestSerialisation(xCollection, false);
}




// match: 0x01247620
void CollectionsHashTable_DeferredOpTest::PerformTest() {
    Asura_SortedCollectionAdapter_DeferredOp<Asura_Collection_HashTable<unsigned int, Asura_String, Asura_Default_Hash<unsigned int> > > xCollection(256);


    TestClear(xCollection);
    TestInsert(xCollection);
    TestIterators(xCollection);
    TestErase(xCollection);
    TestFind(xCollection);
    TestCopy(xCollection);


    TestSerialisation(xCollection, false);
}
// vtable: 0x019A91A8
class CollectionsArrayWrapperTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    CollectionsArrayWrapperTest();
protected:
    virtual void PerformTest();
};


// match: 0x012477E0
void CollectionsArrayWrapperTest::PerformTest() {
    Asura_Collection_ArrayWrapper<int, 4> xArrayWrapper1;
    xArrayWrapper1[0] = 10;
    xArrayWrapper1[1] = 16;
    xArrayWrapper1[2] = 32;
    xArrayWrapper1[3] = 64;

    ASURA_UNITTEST_CHECK_EQUAL(4, xArrayWrapper1.GetSize());
    ASURA_UNITTEST_CHECK_EQUAL(64, xArrayWrapper1[3]);
    ASURA_UNITTEST_CHECK_EQUAL(32, xArrayWrapper1[2]);
    ASURA_UNITTEST_CHECK_EQUAL(16, xArrayWrapper1[1]);
    ASURA_UNITTEST_CHECK_EQUAL(10, xArrayWrapper1[0]);
    ASURA_UNITTEST_CHECK_EQUAL(64, xArrayWrapper1[3]);
    ASURA_UNITTEST_CHECK_EQUAL(32, xArrayWrapper1[2]);
    ASURA_UNITTEST_CHECK_EQUAL(16, xArrayWrapper1[1]);
    ASURA_UNITTEST_CHECK_EQUAL(10, xArrayWrapper1[0]);

    const int iTestArrayWrapper = xArrayWrapper1[3];
    ASURA_UNITTEST_CHECK_EQUAL(64, iTestArrayWrapper);

    Asura_Collection_ArrayWrapper<int, 4> xArrayWrapper2(xArrayWrapper1);
    Asura_Collection_ArrayWrapper<int, 4> xArrayWrapper3;
    xArrayWrapper3 = xArrayWrapper2;

    ASURA_UNITTEST_CHECK_EQUAL(4, xArrayWrapper3.GetSize());
    ASURA_UNITTEST_CHECK_EQUAL(64, xArrayWrapper3[3]);
    ASURA_UNITTEST_CHECK_EQUAL(32, xArrayWrapper3[2]);
    ASURA_UNITTEST_CHECK_EQUAL(16, xArrayWrapper3[1]);
    ASURA_UNITTEST_CHECK_EQUAL(10, xArrayWrapper3[0]);








    {
        unsigned char ucBuffer[1024];
        Asura_Chunk_Memory_Stream xWriteStream(1024, ucBuffer);
        Asura_Chunk_Memory_Stream xReadStream(1024, ucBuffer);






        Asura_CollectionHelper_Serialisation::WriteToChunkStream(xArrayWrapper1, xWriteStream);
        Asura_CollectionHelper_Serialisation::ReadFromChunkStream(xArrayWrapper2, xReadStream);

        Asura_Collection_ArrayWrapper<int, 4>::ConstIterator xIterator1 = xArrayWrapper1.GetBegin();
        Asura_Collection_ArrayWrapper<int, 4>::ConstIterator xIterator2 = xArrayWrapper2.GetBegin();

        for (; xIterator1.IsIterating() && xIterator2.IsIterating(); xIterator1.Next(), xIterator2.Next()) {

            ASURA_UNITTEST_CHECK(xIterator1.GetData() == xIterator2.GetData());
        }

        ASURA_UNITTEST_CHECK(xIterator1.IsDone() == xIterator2.IsDone());
    }
}






// match: 0x01248930
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void CollectionsFlagArrayTest::PerformTest() {

    {
        Asura_Collection_BitSet<4> xBitSet;
        xBitSet[0] = true;
        xBitSet[1] = false;
        xBitSet[2] = true;
        xBitSet[3] = false;


        ASURA_UNITTEST_CHECK_EQUAL(4, xBitSet.GetSize());

        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[3]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[2]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[1]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[0]);

        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[3]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[2]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[1]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[0]);


        const bool bTestBitSet = xBitSet[2];
        ASURA_UNITTEST_CHECK_EQUAL(true, bTestBitSet);


        Asura_Collection_BitSet<4> xBitSet2(xBitSet);
        Asura_Collection_BitSet<4> xBitSet3;
        xBitSet3 = xBitSet2;

        ASURA_UNITTEST_CHECK_EQUAL(4, xBitSet3.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet3[3]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet3[2]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet3[1]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet3[0]);
    }



    {
        Asura_Collection_BitSet<128> xBitSet;
        xBitSet[31] = true;

        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[31]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[30]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[32]);

        const bool bTestBitSet = xBitSet[31];
        ASURA_UNITTEST_CHECK_EQUAL(true, bTestBitSet);


        Asura_Collection_BitSet<128> xBitSet2;
        xBitSet2[32] = true;

        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet2.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet2[32]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet2[31]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet2[33]);

        const bool bTestBitSet2 = xBitSet2[32];
        ASURA_UNITTEST_CHECK_EQUAL(true, bTestBitSet2);


        Asura_Collection_BitSet<128> xBitSet3(xBitSet);
        Asura_Collection_BitSet<128> xBitSet4;
        xBitSet4 = xBitSet3;

        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet4.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet4[31]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet4[30]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet4[32]);


        xBitSet4.SetAllBits(true);
        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet4.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet4[31]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet4[30]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet4[32]);

        xBitSet4.SetAllBits(false);
        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet4.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet4[31]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet4[30]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet4[32]);
    }



    {
        Asura_Collection_BitSet<128> xBitSetMOper_TRUE;
        xBitSetMOper_TRUE.SetAllBits(true);


        Asura_Collection_BitSet<128> xBitSetMOper_TEST;





        xBitSetMOper_TEST.SetAllBits(false);
        xBitSetMOper_TEST[65] = true;
        xBitSetMOper_TEST ^= xBitSetMOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetMOper_TEST[65]);




        xBitSetMOper_TEST.SetAllBits(false);
        xBitSetMOper_TEST[65] = true;
        xBitSetMOper_TEST &= xBitSetMOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetMOper_TEST[65]);




        xBitSetMOper_TEST.SetAllBits(false);
        xBitSetMOper_TEST[65] = true;
        xBitSetMOper_TEST |= xBitSetMOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetMOper_TEST[65]);

        xBitSetMOper_TEST.SetAllBits(false);
        xBitSetMOper_TEST |= xBitSetMOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetMOper_TEST[65]);





        {
            Asura_Collection_BitSet<40> xBitSetLS_1;
            xBitSetLS_1.SetAllBits(false);

            xBitSetLS_1[30] = true;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1[30]);

            xBitSetLS_1 <<= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_1[30]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1[31]);

            xBitSetLS_1 <<= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_1[31]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1[32]);

            xBitSetLS_1 <<= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_1[32]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1[33]);

            Asura_Collection_BitSet<41> xBitSetLS_2;
            xBitSetLS_2.SetAllBits(false);

            xBitSetLS_2[29] = true;
            xBitSetLS_2[31] = true;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[29]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[31]);

            xBitSetLS_2 <<= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[29]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[31]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[32]);

            xBitSetLS_2 <<= 3;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[31]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[32]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[33]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[34]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[35]);

            xBitSetLS_2 <<= 5;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[33]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[34]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[35]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[38]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[40]);
        }




        {
            Asura_Collection_BitSet<40> xBitSetRS_1;
            xBitSetRS_1.SetAllBits(false);

            xBitSetRS_1[33] = true;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1[33]);

            xBitSetRS_1 >>= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_1[33]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1[32]);

            xBitSetRS_1 >>= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_1[32]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1[31]);

            xBitSetRS_1 >>= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_1[31]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1[30]);

            Asura_Collection_BitSet<41> xBitSetRS_2;
            xBitSetRS_2.SetAllBits(false);

            xBitSetRS_2[40] = true;
            xBitSetRS_2[38] = true;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[40]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[38]);

            xBitSetRS_2 >>= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[40]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[38]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[37]);

            xBitSetRS_2 >>= 3;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[38]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[37]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[36]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[35]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[34]);

            xBitSetRS_2 >>= 5;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[36]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[35]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[34]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[31]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[29]);
        }
    }



    {
        Asura_Collection_BitSet<128> xBitSetGOper_TRUE;
        xBitSetGOper_TRUE.SetAllBits(true);


        Asura_Collection_BitSet<128> xBitSetGOper_TEST;


        Asura_Collection_BitSet<128> xBitSetGOper_RESULT;



        xBitSetGOper_TEST.SetAllBits(false);
        xBitSetGOper_TEST[65] = true;

        xBitSetGOper_RESULT.SetAllBits(false);
        xBitSetGOper_RESULT = xBitSetGOper_TEST ^ xBitSetGOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetGOper_RESULT[65]);




        xBitSetGOper_TEST.SetAllBits(false);
        xBitSetGOper_TEST[65] = true;

        xBitSetGOper_RESULT.SetAllBits(false);
        xBitSetGOper_RESULT = xBitSetGOper_TEST & xBitSetGOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOper_RESULT[65]);




        xBitSetGOper_TEST.SetAllBits(false);
        xBitSetGOper_TEST[65] = true;

        xBitSetGOper_RESULT.SetAllBits(false);
        xBitSetGOper_RESULT = xBitSetGOper_TEST | xBitSetGOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOper_RESULT[65]);

        xBitSetGOper_TEST.SetAllBits(false);

        xBitSetGOper_RESULT.SetAllBits(false);
        xBitSetGOper_RESULT = xBitSetGOper_TEST | xBitSetGOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOper_RESULT[65]);



        {
            Asura_Collection_BitSet<24> xBitSetGOper;
            xBitSetGOper[2] = true;
            xBitSetGOper[6] = true;
            xBitSetGOper[13] = true;
            xBitSetGOper[21] = true;
            Asura_Collection_BitSet<24> xBitSetGOper2(xBitSetGOper);

            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOper == xBitSetGOper2);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetGOper != xBitSetGOper2);

            xBitSetGOper[10] = true;

            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOper != xBitSetGOper2);

            Asura_Collection_BitSet<128> xBitSetGOperLarge;
            xBitSetGOperLarge[5] = true;
            xBitSetGOperLarge[50] = true;
            xBitSetGOperLarge[78] = true;
            xBitSetGOperLarge[113] = true;
            Asura_Collection_BitSet<128> xBitSetGOperLarge2(xBitSetGOperLarge);

            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOperLarge == xBitSetGOperLarge2);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetGOperLarge != xBitSetGOperLarge2);

            xBitSetGOperLarge[60] = true;

            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOperLarge != xBitSetGOperLarge2);
        }


        {
            Asura_Collection_BitSet<8> xBitSetGOper1;
            Asura_Collection_BitSet<8> xBitSetGOper2;
            Asura_Collection_BitSet<8> xBitSetGOper3;

            xBitSetGOper1[0] = true;
            xBitSetGOper1[1] = true;
            xBitSetGOper1[2] = true;
            xBitSetGOper1[3] = true;

            xBitSetGOper2[4] = true;
            xBitSetGOper2[5] = true;
            xBitSetGOper2[6] = true;
            xBitSetGOper2[7] = true;

            xBitSetGOper3 = ~xBitSetGOper1;

            bool bOppositesEqual = xBitSetGOper3 == xBitSetGOper2;

            ASURA_UNITTEST_CHECK_EQUAL(true, bOppositesEqual);

            Asura_Collection_BitSet<40> xBitSetGOper4;
            Asura_Collection_BitSet<40> xBitSetGOper5;
            Asura_Collection_BitSet<40> xBitSetGOper6;

            for (int i = 0; i < 20; ++i) {

                xBitSetGOper4[i] = true;
            }

            for (int i = 20; i < 40; ++i) {

                xBitSetGOper5[i] = true;
            }

            xBitSetGOper6 = ~xBitSetGOper4;

            bool bOppositesEqual2 = xBitSetGOper6 == xBitSetGOper5;

            ASURA_UNITTEST_CHECK_EQUAL(true, bOppositesEqual2);
        }



        {
            Asura_Collection_BitSet<50> xBitSetLS_Original;
            xBitSetLS_Original[29] = true;
            xBitSetLS_Original[31] = true;

            Asura_Collection_BitSet<50> xBitSetLS_1(xBitSetLS_Original);
            Asura_Collection_BitSet<50> xBitSetLS_2;

            xBitSetLS_2.SetAllBits(false);

            xBitSetLS_2 = xBitSetLS_1 << 1;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1 == xBitSetLS_Original);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[31]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[32]);

            xBitSetLS_2 = xBitSetLS_1 << 5;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1 == xBitSetLS_Original);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[34]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[35]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[36]);

            xBitSetLS_2 = xBitSetLS_1 << 15;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1 == xBitSetLS_Original);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[44]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[45]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[46]);
        }


        {
            Asura_Collection_BitSet<50> xBitSetRS_Original;
            xBitSetRS_Original[45] = true;
            xBitSetRS_Original[43] = true;

            Asura_Collection_BitSet<50> xBitSetRS_1(xBitSetRS_Original);
            Asura_Collection_BitSet<50> xBitSetRS_2;

            xBitSetRS_2.SetAllBits(false);

            xBitSetRS_2 = xBitSetRS_1 >> 1;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1 == xBitSetRS_Original);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[44]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[43]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[42]);

            xBitSetRS_2 = xBitSetRS_1 >> 5;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1 == xBitSetRS_Original);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[40]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[38]);

            xBitSetRS_2 = xBitSetRS_1 >> 15;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1 == xBitSetRS_Original);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[29]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[28]);
        }
    }
}
// match: 0x012526F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void CollectionsDynamicFlagArrayTest::PerformTest() {

    {
        Asura_Collection_Dynamic_BitSet xBitSet(4);
        xBitSet[0] = true;
        xBitSet[1] = false;
        xBitSet[2] = true;
        xBitSet[3] = false;


        ASURA_UNITTEST_CHECK_EQUAL(4, xBitSet.GetSize());

        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[3]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[2]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[1]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[0]);

        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[3]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[2]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[1]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[0]);


        const bool bTestBitSet = xBitSet[2];
        ASURA_UNITTEST_CHECK_EQUAL(true, bTestBitSet);


        Asura_Collection_Dynamic_BitSet xBitSet2(xBitSet);
        Asura_Collection_Dynamic_BitSet xBitSet3;
        xBitSet3 = xBitSet2;

        ASURA_UNITTEST_CHECK_EQUAL(4, xBitSet3.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet3[3]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet3[2]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet3[1]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet3[0]);

        xBitSet3.Reserve(100);

        ASURA_UNITTEST_CHECK_EQUAL(100, xBitSet3.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet3[3]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet3[2]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet3[1]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet3[0]);


        xBitSet3.Reset();
        ASURA_UNITTEST_CHECK_EQUAL(0, xBitSet3.GetCapacity());

    }



    {
        Asura_Collection_Dynamic_BitSet xBitSet(128);

        xBitSet[31] = true;

        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[31]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[30]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[32]);

        const bool bTestBitSet = xBitSet[31];
        ASURA_UNITTEST_CHECK_EQUAL(true, bTestBitSet);


        Asura_Collection_Dynamic_BitSet xBitSet2;
        xBitSet2.Reserve(128);

        xBitSet2[32] = true;

        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet2.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet2[32]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet2[31]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet2[33]);

        const bool bTestBitSet2 = xBitSet2[32];
        ASURA_UNITTEST_CHECK_EQUAL(true, bTestBitSet2);


        Asura_Collection_Dynamic_BitSet xBitSet3(xBitSet);
        Asura_Collection_Dynamic_BitSet xBitSet4;
        xBitSet4 = xBitSet3;

        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet4.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet4[31]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet4[30]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet4[32]);


        xBitSet4.SetAllBits(true);
        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet4.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet4[31]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet4[30]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet4[32]);

        xBitSet4.SetAllBits(false);
        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet4.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet4[31]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet4[30]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet4[32]);
    }



    {
        Asura_Collection_Dynamic_BitSet xBitSetMOper_TRUE(128);
        xBitSetMOper_TRUE.SetAllBits(true);


        Asura_Collection_Dynamic_BitSet xBitSetMOper_TEST(128);





        xBitSetMOper_TEST.SetAllBits(false);
        xBitSetMOper_TEST[65] = true;
        xBitSetMOper_TEST ^= xBitSetMOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetMOper_TEST[65]);




        xBitSetMOper_TEST.SetAllBits(false);
        xBitSetMOper_TEST[65] = true;
        xBitSetMOper_TEST &= xBitSetMOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetMOper_TEST[65]);




        xBitSetMOper_TEST.SetAllBits(false);
        xBitSetMOper_TEST[65] = true;
        xBitSetMOper_TEST |= xBitSetMOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetMOper_TEST[65]);

        xBitSetMOper_TEST.SetAllBits(false);
        xBitSetMOper_TEST |= xBitSetMOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetMOper_TEST[65]);




        {
            Asura_Collection_Dynamic_BitSet xBitSetLS_1(40);

            xBitSetLS_1[30] = true;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1[30]);

            xBitSetLS_1 <<= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_1[30]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1[31]);

            xBitSetLS_1 <<= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_1[31]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1[32]);

            xBitSetLS_1 <<= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_1[32]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1[33]);

            Asura_Collection_BitSet<41> xBitSetLS_2;
            xBitSetLS_2.SetAllBits(false);

            xBitSetLS_2[29] = true;
            xBitSetLS_2[31] = true;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[29]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[31]);

            xBitSetLS_2 <<= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[29]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[31]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[32]);

            xBitSetLS_2 <<= 3;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[31]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[32]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[33]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[34]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[35]);

            xBitSetLS_2 <<= 5;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[33]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[34]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[35]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[38]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[40]);
        }



        {
            Asura_Collection_Dynamic_BitSet xBitSetRS_1(40);
            xBitSetRS_1.SetAllBits(false);

            xBitSetRS_1[33] = true;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1[33]);

            xBitSetRS_1 >>= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_1[33]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1[32]);

            xBitSetRS_1 >>= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_1[32]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1[31]);

            xBitSetRS_1 >>= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_1[31]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1[30]);

            Asura_Collection_BitSet<41> xBitSetRS_2;
            xBitSetRS_2.SetAllBits(false);

            xBitSetRS_2[40] = true;
            xBitSetRS_2[38] = true;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[40]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[38]);

            xBitSetRS_2 >>= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[40]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[38]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[37]);

            xBitSetRS_2 >>= 3;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[38]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[37]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[36]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[35]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[34]);

            xBitSetRS_2 >>= 5;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[36]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[35]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[34]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[31]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[29]);
        }
    }



    {
        Asura_Collection_Dynamic_BitSet xBitSetGOper_TRUE(128);
        xBitSetGOper_TRUE.SetAllBits(true);


        Asura_Collection_Dynamic_BitSet xBitSetGOper_TEST(128);


        Asura_Collection_Dynamic_BitSet xBitSetGOper_RESULT(128);



        xBitSetGOper_TEST.SetAllBits(false);
        xBitSetGOper_TEST[65] = true;

        xBitSetGOper_RESULT.SetAllBits(false);
        xBitSetGOper_RESULT = xBitSetGOper_TEST ^ xBitSetGOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetGOper_RESULT[65]);




        xBitSetGOper_TEST.SetAllBits(false);
        xBitSetGOper_TEST[65] = true;

        xBitSetGOper_RESULT.SetAllBits(false);
        xBitSetGOper_RESULT = xBitSetGOper_TEST & xBitSetGOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOper_RESULT[65]);




        xBitSetGOper_TEST.SetAllBits(false);
        xBitSetGOper_TEST[65] = true;

        xBitSetGOper_RESULT.SetAllBits(false);
        xBitSetGOper_RESULT = xBitSetGOper_TEST | xBitSetGOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOper_RESULT[65]);

        xBitSetGOper_TEST.SetAllBits(false);

        xBitSetGOper_RESULT.SetAllBits(false);
        xBitSetGOper_RESULT = xBitSetGOper_TEST | xBitSetGOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOper_RESULT[65]);



        {
            Asura_Collection_Dynamic_BitSet xBitSetGOper(24);
            xBitSetGOper[2] = true;
            xBitSetGOper[6] = true;
            xBitSetGOper[13] = true;
            xBitSetGOper[21] = true;
            Asura_Collection_Dynamic_BitSet xBitSetGOper2(xBitSetGOper);

            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOper == xBitSetGOper2);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetGOper != xBitSetGOper2);

            xBitSetGOper[10] = true;

            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOper != xBitSetGOper2);

            Asura_Collection_Dynamic_BitSet xBitSetGOperLarge(128);
            xBitSetGOperLarge[5] = true;
            xBitSetGOperLarge[50] = true;
            xBitSetGOperLarge[78] = true;
            xBitSetGOperLarge[113] = true;
            Asura_Collection_Dynamic_BitSet xBitSetGOperLarge2(32);
            xBitSetGOperLarge2 = xBitSetGOperLarge;

            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOperLarge == xBitSetGOperLarge2);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetGOperLarge != xBitSetGOperLarge2);

            xBitSetGOperLarge[60] = true;

            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOperLarge != xBitSetGOperLarge2);
        }


        {
            Asura_Collection_Dynamic_BitSet xBitSetGOper1(8);
            Asura_Collection_Dynamic_BitSet xBitSetGOper2(8);
            Asura_Collection_Dynamic_BitSet xBitSetGOper3(8);

            xBitSetGOper1[0] = true;
            xBitSetGOper1[1] = true;
            xBitSetGOper1[2] = true;
            xBitSetGOper1[3] = true;

            xBitSetGOper2[4] = true;
            xBitSetGOper2[5] = true;
            xBitSetGOper2[6] = true;
            xBitSetGOper2[7] = true;

            xBitSetGOper3 = ~xBitSetGOper1;

            bool bOppositesEqual = xBitSetGOper3 == xBitSetGOper2;

            ASURA_UNITTEST_CHECK_EQUAL(true, bOppositesEqual);

            Asura_Collection_Dynamic_BitSet xBitSetGOper4(40);
            Asura_Collection_Dynamic_BitSet xBitSetGOper5(40);
            Asura_Collection_Dynamic_BitSet xBitSetGOper6(40);

            for (int i = 0; i < 20; ++i) {

                xBitSetGOper4[i] = true;
            }

            for (int i = 20; i < 40; ++i) {

                xBitSetGOper5[i] = true;
            }

            xBitSetGOper6 = ~xBitSetGOper4;

            bool bOppositesEqual2 = xBitSetGOper6 == xBitSetGOper5;

            ASURA_UNITTEST_CHECK_EQUAL(true, bOppositesEqual2);
        }



        {
            Asura_Collection_Dynamic_BitSet xBitSetLS_Original(50);
            xBitSetLS_Original[29] = true;
            xBitSetLS_Original[31] = true;

            Asura_Collection_Dynamic_BitSet xBitSetLS_1(xBitSetLS_Original);
            Asura_Collection_Dynamic_BitSet xBitSetLS_2(50);

            xBitSetLS_2.SetAllBits(false);

            xBitSetLS_2 = xBitSetLS_1 << 1;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1 == xBitSetLS_Original);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[31]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[32]);

            xBitSetLS_2 = xBitSetLS_1 << 5;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1 == xBitSetLS_Original);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[34]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[35]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[36]);

            xBitSetLS_2 = xBitSetLS_1 << 15;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1 == xBitSetLS_Original);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[44]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[45]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[46]);
        }


        {
            Asura_Collection_Dynamic_BitSet xBitSetRS_Original(50);
            xBitSetRS_Original[45] = true;
            xBitSetRS_Original[43] = true;

            Asura_Collection_Dynamic_BitSet xBitSetRS_1(xBitSetRS_Original);
            Asura_Collection_Dynamic_BitSet xBitSetRS_2(50);

            xBitSetRS_2.SetAllBits(false);

            xBitSetRS_2 = xBitSetRS_1 >> 1;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1 == xBitSetRS_Original);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[44]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[43]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[42]);

            xBitSetRS_2 = xBitSetRS_1 >> 5;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1 == xBitSetRS_Original);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[40]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[38]);

            xBitSetRS_2 = xBitSetRS_1 >> 15;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1 == xBitSetRS_Original);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[29]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[28]);
        }
    }
}

// match: 0x0125C600
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void CollectionsWrapperFlagArrayTest::PerformTest() {


    {
        unsigned char uFlags = 0xff;

        Asura_Collection_Wrapper_BitSet<unsigned char> xBitSet(&uFlags, 4);

        xBitSet.SetAllBits(false);

        ASURA_UNITTEST_CHECK_EQUAL(0xf0, uFlags);

        unsigned char uFlags2 = 0xee;
        Asura_Collection_Wrapper_BitSet<unsigned char> xBitSet2(&uFlags2, 4);
        xBitSet2 = xBitSet;
        ASURA_UNITTEST_CHECK_EQUAL(0xe0, uFlags2);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet == xBitSet2);

        uFlags = 0;

        xBitSet[0] = true;
        xBitSet[1] = false;
        xBitSet[2] = true;
        xBitSet[3] = false;


        ASURA_UNITTEST_CHECK_EQUAL(4, xBitSet.GetSize());

        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[3]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[2]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[1]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[0]);

        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[3]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[2]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[1]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[0]);

        ASURA_UNITTEST_CHECK_EQUAL(true, uFlags == 5);


        const bool bTestBitSet = xBitSet[2];
        ASURA_UNITTEST_CHECK_EQUAL(true, bTestBitSet);
    }



    {
        unsigned int uFlags[32];
        Asura_Collection_Wrapper_BitSet<unsigned int> xBitSet(uFlags, 128);
        xBitSet.SetAllBits(false);

        xBitSet[31] = true;

        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet[31]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[30]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet[32]);

        const bool bTestBitSet = xBitSet[31];
        ASURA_UNITTEST_CHECK_EQUAL(true, bTestBitSet);


        unsigned int uFlags2[32];
        Asura_Collection_Wrapper_BitSet<unsigned int> xBitSet2(uFlags2, 128);
        xBitSet2.SetAllBits(false);

        xBitSet2[32] = true;

        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet2.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet2[32]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet2[31]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet2[33]);

        const bool bTestBitSet2 = xBitSet2[32];
        ASURA_UNITTEST_CHECK_EQUAL(true, bTestBitSet2);


        xBitSet2.SetAllBits(true);
        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet2.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet2[31]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet2[30]);
        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSet2[32]);

        xBitSet2.SetAllBits(false);
        ASURA_UNITTEST_CHECK_EQUAL(128, xBitSet2.GetSize());
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet2[31]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet2[30]);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSet2[32]);
    }



    {
        unsigned int uFlags[32];
        Asura_Collection_Wrapper_BitSet<unsigned int> xBitSetMOper_TRUE(uFlags, 128);
        xBitSetMOper_TRUE.SetAllBits(true);


        unsigned int uFlags2[32];
        Asura_Collection_Wrapper_BitSet<unsigned int> xBitSetMOper_TEST(uFlags2, 128);





        xBitSetMOper_TEST.SetAllBits(false);
        xBitSetMOper_TEST[65] = true;
        xBitSetMOper_TEST ^= xBitSetMOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetMOper_TEST[65]);





        xBitSetMOper_TEST.SetAllBits(false);
        xBitSetMOper_TEST[65] = true;
        xBitSetMOper_TEST &= xBitSetMOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetMOper_TEST[65]);




        xBitSetMOper_TEST.SetAllBits(false);
        xBitSetMOper_TEST[65] = true;
        xBitSetMOper_TEST |= xBitSetMOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetMOper_TEST[65]);

        xBitSetMOper_TEST.SetAllBits(false);
        xBitSetMOper_TEST |= xBitSetMOper_TRUE;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetMOper_TEST[65]);




        {
            Asura_Collection_Wrapper_BitSet<unsigned int> xBitSetLS_1(uFlags, 40);
            xBitSetMOper_TRUE.SetAllBits(false);

            xBitSetLS_1[30] = true;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1[30]);

            xBitSetLS_1 <<= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_1[30]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1[31]);

            xBitSetLS_1 <<= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_1[31]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1[32]);

            xBitSetLS_1 <<= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_1[32]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_1[33]);

            Asura_Collection_BitSet<41> xBitSetLS_2;
            xBitSetLS_2.SetAllBits(false);

            xBitSetLS_2[29] = true;
            xBitSetLS_2[31] = true;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[29]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[31]);

            xBitSetLS_2 <<= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[29]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[31]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[32]);

            xBitSetLS_2 <<= 3;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[31]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[32]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[33]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[34]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[35]);

            xBitSetLS_2 <<= 5;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[33]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[34]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[35]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[38]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetLS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetLS_2[40]);

        }



        {
            Asura_Collection_Wrapper_BitSet<unsigned int> xBitSetRS_1(uFlags, 40);
            xBitSetRS_1.SetAllBits(false);

            xBitSetRS_1[33] = true;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1[33]);

            xBitSetRS_1 >>= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_1[33]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1[32]);

            xBitSetRS_1 >>= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_1[32]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1[31]);

            xBitSetRS_1 >>= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_1[31]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_1[30]);

            Asura_Collection_BitSet<41> xBitSetRS_2;
            xBitSetRS_2.SetAllBits(false);

            xBitSetRS_2[40] = true;
            xBitSetRS_2[38] = true;
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[40]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[38]);

            xBitSetRS_2 >>= 1;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[40]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[38]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[37]);

            xBitSetRS_2 >>= 3;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[39]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[38]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[37]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[36]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[35]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[34]);

            xBitSetRS_2 >>= 5;
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[36]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[35]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[34]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[31]);
            ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetRS_2[30]);
            ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetRS_2[29]);
        }
    }





    {
        unsigned char uFlags2[32];
        Asura_Collection_Wrapper_BitSet<unsigned char> xBitSetGOper(uFlags2, 21);
        xBitSetGOper.SetAllBits(false);

        xBitSetGOper[2] = true;
        xBitSetGOper[6] = true;
        xBitSetGOper[13] = true;
        xBitSetGOper[18] = true;

        unsigned char uFlags3[32];
        Asura_Collection_Wrapper_BitSet<unsigned char> xBitSetGOper2(uFlags3, 21);
        xBitSetGOper2 = xBitSetGOper;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOper == xBitSetGOper2);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetGOper != xBitSetGOper2);

        xBitSetGOper[10] = true;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOper != xBitSetGOper2);

        unsigned int uFlags4[32];
        Asura_Collection_Wrapper_BitSet<unsigned int> xBitSetGOperLarge(uFlags4, 128);
        xBitSetGOperLarge.SetAllBits(false);
        xBitSetGOperLarge[5] = true;
        xBitSetGOperLarge[50] = true;
        xBitSetGOperLarge[78] = true;
        xBitSetGOperLarge[113] = true;
        unsigned int uFlags5[32];
        Asura_Collection_Wrapper_BitSet<unsigned int> xBitSetGOperLarge2(uFlags5, 128);

        xBitSetGOperLarge2 = xBitSetGOperLarge;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOperLarge == xBitSetGOperLarge2);
        ASURA_UNITTEST_CHECK_EQUAL(false, xBitSetGOperLarge != xBitSetGOperLarge2);

        xBitSetGOperLarge[60] = true;

        ASURA_UNITTEST_CHECK_EQUAL(true, xBitSetGOperLarge != xBitSetGOperLarge2);
    }

}







// match: 0x01264980
static bool ConstRingBufferTest(const Asura_Collection_RingBuffer<int> &xRingBuffer) {

    Asura_Collection_RingBuffer<int>::ConstIterator xIter = xRingBuffer.GetBegin();
    Asura_Collection_RingBuffer<int>::ConstIterator xEnd = xRingBuffer.GetEnd();

    for (; xIter != xEnd; xIter.Next()) {

        if (xIter.GetData() == 8) {

            return true;
        }
    }

    return false;
}
// match: 0x01263110
void CollectionsRingBufferTest::PerformTest() {
    Asura_Collection_RingBuffer<int> xRingBuffer(10);

    for (int i = 0; i < 5; ++i) {

        ASURA_UNITTEST_CHECK_EQUAL(true, xRingBuffer.PushBack(i + 5));
        ASURA_UNITTEST_CHECK_EQUAL(true, xRingBuffer.PushFront(4 - i));
    }

    ASURA_UNITTEST_CHECK_EQUAL(true, xRingBuffer.IsFull());


    Asura_Collection_RingBuffer<int> xRingBuffer2(xRingBuffer);


    ASURA_UNITTEST_CHECK_EQUAL(false, xRingBuffer.PushBack(11));

    for (int i = 0; i < 10; ++i) {

        ASURA_UNITTEST_CHECK_EQUAL(i, *xRingBuffer.GetFront());
        ASURA_UNITTEST_CHECK_EQUAL(true, xRingBuffer.PopFront());
    }

    for (int i = 0; i < 10; ++i) {

        ASURA_UNITTEST_CHECK_EQUAL(9 - i, *xRingBuffer2.GetBack());
        ASURA_UNITTEST_CHECK_EQUAL(true, xRingBuffer2.PopBack());
    }

    ASURA_UNITTEST_CHECK_EQUAL(true, xRingBuffer.IsEmpty());

    for (int i = 0; i < 100; ++i) {

        xRingBuffer.PushBackForce(i);
    }

    Asura_Collection_RingBuffer<int>::ConstIterator xIt = xRingBuffer.GetBegin();
    Asura_Collection_RingBuffer<int>::ConstIterator xEndIt = xRingBuffer.GetEnd();
    for (int i = 90; xIt != xEndIt; ++i, xIt.Next()) {

        ASURA_UNITTEST_CHECK_EQUAL(i, xIt.GetData());
    }

    for (int i = 200; i < 300; ++i) {

        xRingBuffer.PushFrontForce(i);
    }

    Asura_Collection_RingBuffer<int>::ConstIterator xIt2 = xRingBuffer.GetBegin();
    for (int i = 299; xIt2 != xEndIt; --i, xIt2.Next()) {

        ASURA_UNITTEST_CHECK_EQUAL(i, xIt2.GetData());
    }

    xRingBuffer.Clear();
    for (int i = 0; i < 4; ++i) {

        xRingBuffer.PushBack(i);
    }

    for (int i = 4; i < 25; ++i) {

        xRingBuffer.PushBack(i);
        ASURA_UNITTEST_CHECK_EQUAL(i - 4, *xRingBuffer.GetFront());
        xRingBuffer.PopFront();
    }

    ASURA_UNITTEST_CHECK_EQUAL(4, xRingBuffer.GetSize());

    for (int i = 0; i < 2; ++i) {

        ASURA_UNITTEST_CHECK_EQUAL(true, xRingBuffer.PopBack());
        ASURA_UNITTEST_CHECK_EQUAL(true, xRingBuffer.PopFront());
    }
    ASURA_UNITTEST_CHECK_EQUAL(true, xRingBuffer.IsEmpty());

    ASURA_UNITTEST_CHECK_EQUAL(true, xRingBuffer.GetBack() == NULL);
    ASURA_UNITTEST_CHECK_EQUAL(true, xRingBuffer.GetFront() == NULL);
    ASURA_UNITTEST_CHECK_EQUAL(false, xRingBuffer.PopFront());
    ASURA_UNITTEST_CHECK_EQUAL(false, xRingBuffer.PopBack());


    for (int i = 0; i < 5; ++i) {

        ASURA_UNITTEST_CHECK_EQUAL(true, xRingBuffer.PushBack(i + 5));
        ASURA_UNITTEST_CHECK_EQUAL(true, xRingBuffer.PushFront(4 - i));
    }

    ASURA_UNITTEST_CHECK_EQUAL(true, ConstRingBufferTest(xRingBuffer));
}

// The original has each instance and constructor on the line above its PerformTest (a TEST macro).

// data: 0x01E596C4
CollectionsLinkedListTest CollectionsLinkedListInstance;
// match: 0x012DEF60
CollectionsLinkedListTest::CollectionsLinkedListTest() : PARENT("Collections: LinkedList") {}

// data: 0x01E596E4
CollectionsLinkedList_DeferredOpTest CollectionsLinkedList_DeferredOpInstance;
// match: 0x012DF1E0
CollectionsLinkedList_DeferredOpTest::CollectionsLinkedList_DeferredOpTest() : PARENT("Collections: LinkedList_DeferredOp") {}

// data: 0x01E59704
CollectionsVectorTest CollectionsVectorInstance;
// match: 0x012DF460
CollectionsVectorTest::CollectionsVectorTest() : PARENT("Collections: Vector") {}

// data: 0x01E59724
CollectionsVector_DeferredOpTest CollectionsVector_DeferredOpInstance;
// match: 0x012DF6E0
CollectionsVector_DeferredOpTest::CollectionsVector_DeferredOpTest() : PARENT("Collections: Vector_DeferredOp") {}

// data: 0x01E59744
CollectionsSortedVectorTest CollectionsSortedVectorInstance;
// match: 0x012DF960
CollectionsSortedVectorTest::CollectionsSortedVectorTest() : PARENT("Collections: SortedVector") {}

// data: 0x01E59764
CollectionsMultiMapTest CollectionsMultiMapInstance;
// match: 0x012DFBE0
CollectionsMultiMapTest::CollectionsMultiMapTest() : PARENT("Collections: MultiMap") {}

// data: 0x01E59784
CollectionsMapTest CollectionsMapInstance;
// match: 0x012DFE60
CollectionsMapTest::CollectionsMapTest() : PARENT("Collections: Map") {}

// data: 0x01E597A4
CollectionsBinaryTreeTest CollectionsBinaryTreeInstance;
// match: 0x012E00E0
CollectionsBinaryTreeTest::CollectionsBinaryTreeTest() : PARENT("Collections: BinaryTree") {}

// data: 0x01E597C4
CollectionsBinaryTree_DeferredOpTest CollectionsBinaryTree_DeferredOpInstance;
// match: 0x012E0360
CollectionsBinaryTree_DeferredOpTest::CollectionsBinaryTree_DeferredOpTest() : PARENT("Collections: BinaryTree_DeferredOp") {}

// data: 0x01E597E4
CollectionsHashTableTest CollectionsHashTableInstance;
// match: 0x012E05E0
CollectionsHashTableTest::CollectionsHashTableTest() : PARENT("Collections: HashTable") {}

// data: 0x01E59804
CollectionsHashTable_DeferredOpTest CollectionsHashTable_DeferredOpInstance;
// match: 0x012E0860
CollectionsHashTable_DeferredOpTest::CollectionsHashTable_DeferredOpTest() : PARENT("Collections: HashTable_DeferredOp") {}

// data: 0x01E59824
CollectionsArrayWrapperTest CollectionsArrayWrapperInstance;
// match: 0x012E0990
CollectionsArrayWrapperTest::CollectionsArrayWrapperTest() : PARENT("Collections: ArrayWrapper") {}

// data: 0x01E5983C
CollectionsFlagArrayTest CollectionsFlagArrayInstance;
// match: 0x012E0AE0
CollectionsFlagArrayTest::CollectionsFlagArrayTest() : PARENT("Collections: FlagArray") {}

// data: 0x01E59854
CollectionsDynamicFlagArrayTest CollectionsDynamicFlagArrayInstance;
// match: 0x012E0C30
CollectionsDynamicFlagArrayTest::CollectionsDynamicFlagArrayTest() : PARENT("Collections: DynamicFlagArray") {}

// data: 0x01E5986C
CollectionsWrapperFlagArrayTest CollectionsWrapperFlagArrayInstance;
// match: 0x012E0D80
CollectionsWrapperFlagArrayTest::CollectionsWrapperFlagArrayTest() : PARENT("Collections: WrapperFlagArray") {}

// data: 0x01E59884
CollectionsRingBufferTest CollectionsRingBufferInstance;
// match: 0x012E0ED0
CollectionsRingBufferTest::CollectionsRingBufferTest() : PARENT("Collections: RingBuffer") {}
