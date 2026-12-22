#include "UnitTest/Asura_UnitTest.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Collections/Asura_CollectionHelper_Iteration_DeferredOp.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Collections/Asura_Collection_ArrayWrapper.h"
#include "Collections/Asura_Collection_BinaryTree.h"
#include "Collections/Asura_Collection_BitSet.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Asura_Collection_Map.h"
#include "Collections/Asura_Collection_RingBuffer.h"
#include "Collections/Asura_Collection_SortedVector.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_SortAndSearch.h"

static const unsigned int g_uTotalNumbers = 20;
// data: 0x01A307A0
static const char *g_aszNumberStrings[g_uTotalNumbers] = {
    "Zero", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine",
    "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
};
// data: 0x01A30798
static const char *g_szInvalidString = "Invalid";


















// data: 0x01E596C0
static const unsigned int g_uInvalidHash = Asura_GetHashID(g_szInvalidString);



// data: 0x019A75F8
static const unsigned int g_auNumberHashes[g_uTotalNumbers] = {
    0x0038FEA8, 0x0001AE66, 0x0001C24C, 0x0693A59E, 0x00300D26, 0x002FF6B2, 0x0001BCE2, 0x0684400D, 0x05C0908F, 0x003398B2,
    0x0001C01D, 0xB27B1241, 0xCCAEA299, 0x4939FAF7, 0x21AF4D00, 0xCCBC155D, 0x7D6ABEBC, 0xAB51B467, 0x63F7F8DF, 0x16AA328C
};
// data: 0x01A307F0
static unsigned int g_auSortedHashIndices[g_uTotalNumbers] = {
    1, 6, 10, 2, 5, 4, 9, 0, 8, 7, 3, 19, 14, 13, 18, 16, 17, 11, 12, 15
};
// data: 0x01A30840
static unsigned int g_auSortedStringIndices[g_uTotalNumbers] = {
    8, 18, 11, 15, 5, 4, 14, 9, 19, 1, 7, 17, 6, 16, 10, 13, 3, 12, 2, 0
};






























































































template <typename TCollection, typename TKey>
class Asura_UnitTestHelper_GetNumberStringIndex {
public:
    // match: 0x01294470
    unsigned int operator()(const unsigned int uIndex)
    {
        return uIndex;
    }
};

template <typename TCollection>
class Asura_UnitTestHelper_GetNumberStringIndex<TCollection, unsigned int> {
public:
    // match: 0x012949F0
    unsigned int operator()(const unsigned int uIndex)
    {
        if (uIndex < g_uTotalNumbers)
        {
            const unsigned int uSortedIndex = g_auSortedHashIndices[uIndex];

            return uSortedIndex;
        }
        else
        {
            return uIndex;
        }
    }
};

template <typename TCollection>
class Asura_UnitTestHelper_GetNumberStringIndex<TCollection, Asura_String> {
public:
    // match: 0x01294710
    unsigned int operator()(const unsigned int uIndex)
    {
        if (uIndex < g_uTotalNumbers)
        {
            const unsigned int uSortedIndex = g_auSortedStringIndices[uIndex];

            return uSortedIndex;
        }
        else
        {
            return uIndex;
        }
    }
};




template <typename TCollection, typename TKey>
class Asura_UnitTestHelper_GetExpectedString {
public:
    // match: 0x0128F0B0
    const char *operator()(const unsigned int uIndex)
    {
        Asura_UnitTestHelper_GetNumberStringIndex<TCollection, TKey> xGetSortedIndex;
        const unsigned int uSortedIndex = xGetSortedIndex(uIndex);
        const char *szString = (uSortedIndex < g_uTotalNumbers) ? g_aszNumberStrings[uSortedIndex] : g_szInvalidString;

        return szString;
    }
};




template <typename TCollection, typename TKey>
class Asura_UnitTestHelper_GetExpectedHash {
public:
    // match: 0x01294A50
    unsigned int operator()(const unsigned int uIndex)
    {
        Asura_UnitTestHelper_GetNumberStringIndex<TCollection, TKey> xGetSortedIndex;
        const unsigned int uSortedIndex = xGetSortedIndex(uIndex);
        const unsigned int uHash = (uSortedIndex < g_uTotalNumbers) ? g_auNumberHashes[uSortedIndex] : g_uInvalidHash;

        return uHash;
    }
};




template <typename TCollection, typename TKey>
class Asura_UnitTestHelper_FindIterator {
public:
    // match: 0x0128ED50
    typename TCollection::Iterator operator()(TCollection &xCollection, const unsigned int uIndex)
    {
        Asura_UnitTestHelper_GetExpectedString<TCollection, TKey> xGetExpectedString;
        const char *szString = xGetExpectedString(uIndex);

        return xCollection.FindIterator(Asura_String(szString));
    }
};

template <typename TCollection>
class Asura_UnitTestHelper_FindIterator<TCollection, unsigned int> {
public:
    // match: 0x012907D0
    typename TCollection::Iterator operator()(TCollection &xCollection, const unsigned int uIndex)
    {
        Asura_UnitTestHelper_GetExpectedHash<TCollection, unsigned int> xGetExpectedHash;
        const unsigned int uHash = xGetExpectedHash(uIndex);

        return xCollection.FindIterator(uHash);
    }
};




template <typename TCollection, typename TKey>
class Asura_UnitTestHelper_Erase {
public:
    // match: 0x0128EC80
    bool operator()(TCollection &xCollection, const unsigned int uIndex)
    {
        Asura_UnitTestHelper_FindIterator<TCollection, TKey> xFindIterator;
        typename TCollection::Iterator xIterator = xFindIterator(xCollection, uIndex);

        return xCollection.Erase(xIterator);
    }
};




template <typename TCollection, typename TKey>
class Asura_UnitTestHelper_Insert {
public:
    // match: 0x0128EF80
    bool operator()(TCollection &xCollection, const unsigned int uIndex)
    {
        const char *szString = g_aszNumberStrings[uIndex];

        return xCollection.Insert(Asura_String(szString));
    }
};

template <typename TCollection>
class Asura_UnitTestHelper_Insert<TCollection, unsigned int> {
public:
    // match: 0x01290B90
    bool operator()(TCollection &xCollection, const unsigned int uIndex)
    {
        const unsigned int uHash = g_auNumberHashes[uIndex];
        const char *szString = g_aszNumberStrings[uIndex];

        return xCollection.Insert(uHash, Asura_String(szString));
    }
};

template <typename TCollection, typename TKey>
class Asura_UnitTestHelper_InsertReturningIterator {
public:
    // match: 0x0128F020
    typename TCollection::Iterator operator()(TCollection &xCollection, const unsigned int uIndex)
    {
        const char *szString = g_aszNumberStrings[uIndex];

        return xCollection.InsertReturningIterator(Asura_String(szString));
    }
};

template <typename TCollection>
class Asura_UnitTestHelper_InsertReturningIterator<TCollection, unsigned int> {
public:
    // match: 0x01290C40
    typename TCollection::Iterator operator()(TCollection &xCollection, const unsigned int uIndex)
    {
        const unsigned int uHash = g_auNumberHashes[uIndex];
        const char *szString = g_aszNumberStrings[uIndex];

        return xCollection.InsertReturningIterator(uHash, Asura_String(szString));
    }
};








template <typename TCollection, typename TKey>
class Asura_UnitTest_Collection : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
protected:
    Asura_UnitTestHelper_Erase<TCollection, TKey> m_xErase;
    Asura_UnitTestHelper_FindIterator<TCollection, TKey> m_xFindIterator;
    Asura_UnitTestHelper_Insert<TCollection, TKey> m_xInsert;
    Asura_UnitTestHelper_InsertReturningIterator<TCollection, TKey> m_xInsertReturningIterator;
    Asura_UnitTestHelper_GetNumberStringIndex<TCollection, TKey> m_xGetNumberStringIndex;
    Asura_UnitTestHelper_GetExpectedHash<TCollection, TKey> m_xGetExpectedHash;
    Asura_UnitTestHelper_GetExpectedString<TCollection, TKey> m_xGetExpectedString;
private:
    Asura_UnitTest_Collection(const Asura_UnitTest_Collection<TCollection, TKey> &);
    Asura_UnitTest_Collection();
    Asura_UnitTest_Collection<TCollection, TKey> &operator=(const Asura_UnitTest_Collection<TCollection, TKey> &);
protected:





    // match: 0x012DF0E0
    Asura_UnitTest_Collection(const char *szName) : PARENT(szName) {}
    void InitialiseEmpty(TCollection &xCollection);
    void InitialiseFull(TCollection &xCollection);
    void TestClear(TCollection &xCollection);
    void TestSerialisation(TCollection &xCollection, const bool bPreserveOrder);
    void TestReserveSizeAndCapacity(TCollection &xCollection);
    void TestIterators(TCollection &xCollection);
    void TestExpectedOrder(TCollection &xCollection);
    void TestGetFrontAndBack(TCollection &xCollection);
    void TestErase(TCollection &xCollection);
    void TestInsert(TCollection &xCollection);
    void TestInsertReturningIterator(TCollection &xCollection);
    void TestFind(TCollection &xCollection);
    void TestPushPop(TCollection &xCollection);
    void TestAlgorithmSort(TCollection &xCollection);
    void TestCopy(TCollection &xCollection);
    void TestUnion();
    void TestIncludes();
    void TestSwap(TCollection &xCollection);
    void TestTransform();
    template <typename TIterator> unsigned int FillDataUsingIterator(TCollection &xCollection, Asura_String *axData, const bool bSort);
    template <typename TIterator> void TestIterationCoversAllEntries(TCollection &xCollection);
    template <typename TIterator> void TestIteratorCatagory(TCollection &xCollection, Asura_IteratorTag_Forward);
    template <typename TIterator> void TestIteratorCatagory(TCollection &xCollection, Asura_IteratorTag_Bidirectional);
    template <typename TIterator> void TestIteratorCatagory(TCollection &xCollection, Asura_IteratorTag_RandomAccess);
};


























// match: 0x01296980
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::InitialiseFull(TCollection &xCollection)
{

    xCollection.Clear();

    for (unsigned int u = 0; u < g_uTotalNumbers; u++)
    {
        m_xInsert(xCollection, u);
    }
}



// match: 0x01296920
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::InitialiseEmpty(TCollection &xCollection)
{
    xCollection.Clear();
}




// match: 0x01296D30
template <typename TCollection, typename TKey>
template <typename TIterator>
unsigned int Asura_UnitTest_Collection<TCollection, TKey>::FillDataUsingIterator(TCollection &xCollection, Asura_String *axData, const bool bSort)
{
    unsigned int uIndex = 0;

    for (unsigned int u = 0; u < g_uTotalNumbers; u++)
    {
        axData[u].MakeBlank();
    }



    for (TIterator xIterator(xCollection.GetBegin()); xIterator.IsIterating(); xIterator.Next(), uIndex++)
    {
        axData[uIndex] = xIterator.GetData();
    }


    if (bSort)
    {
        Asura_SortAndSearch::Quicksort(axData, uIndex, Asura_SortAndSearch::SortAscending<Asura_String>);
    }
    return uIndex;
}



// match: 0x012665E0
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestClear(TCollection &xCollection)
{

    xCollection.Clear();


    ASURA_UNITTEST_CHECK(xCollection.GetSize() == 0);
    ASURA_UNITTEST_CHECK(xCollection.IsEmpty());
}



// match: 0x0126EF90
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestReserveSizeAndCapacity(TCollection &xCollection)
{
    const unsigned int uHalfNumEntries = g_uTotalNumbers / 2;
    TCollection xNewCollection(uHalfNumEntries);


    ASURA_UNITTEST_CHECK(xNewCollection.GetCapacity() == uHalfNumEntries);
    ASURA_UNITTEST_CHECK(xNewCollection.GetSize() == 0);
    ASURA_UNITTEST_CHECK(xNewCollection.IsEmpty());


    for (unsigned int u = 0; u < uHalfNumEntries; u++)
    {
        ASURA_UNITTEST_CHECK(m_xInsert(xNewCollection, u));
    }
    ASURA_UNITTEST_CHECK(xNewCollection.GetSize() == uHalfNumEntries);
    ASURA_UNITTEST_CHECK(xNewCollection.IsFull());


    xNewCollection.Reserve(g_uTotalNumbers);

    ASURA_UNITTEST_CHECK(xNewCollection.GetCapacity() == g_uTotalNumbers);
    ASURA_UNITTEST_CHECK(xNewCollection.GetSize() == uHalfNumEntries);


    for (unsigned int u = uHalfNumEntries; u < g_uTotalNumbers; u++)
    {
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
template <typename TCollection, typename TKey>
template <typename TIterator>
void Asura_UnitTest_Collection<TCollection, TKey>::TestIterationCoversAllEntries(TCollection &xCollection)
{
    Asura_String axData[g_uTotalNumbers];
    const unsigned int uNumEntries = FillDataUsingIterator<TIterator>(xCollection, axData, true);


    ASURA_UNITTEST_CHECK(uNumEntries == g_uTotalNumbers);


    for (unsigned int u = 0; u < uNumEntries; u++)
    {
        const unsigned int uSortedIndex = g_auSortedStringIndices[u];
        Asura_String xExpectedString(g_aszNumberStrings[uSortedIndex]);
        const Asura_String &xActualString = axData[u];

        ASURA_UNITTEST_CHECK(xExpectedString == xActualString);
    }
}



// match: 0x01266F40
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestIterators(TCollection &xCollection)
{

    {
        TCollection xNewCollection;

        {
            typename TCollection::Iterator xIt = xNewCollection.GetBegin();


            ASURA_UNITTEST_CHECK(xIt.IsDone());
            ASURA_UNITTEST_CHECK(!xIt.IsIterating());
            xIt.Next();
        }

        {
            typename TCollection::Iterator xIt = m_xFindIterator(xNewCollection, g_uTotalNumbers / 2);


            ASURA_UNITTEST_CHECK(xIt.IsDone());
            ASURA_UNITTEST_CHECK(!xIt.IsIterating());
            xIt.Next();
        }
    }


    InitialiseFull(xCollection);


    TestIterationCoversAllEntries<typename TCollection::ConstIterator>(xCollection);
    TestIterationCoversAllEntries<typename TCollection::Iterator>(xCollection);

    TestIteratorCatagory<typename TCollection::ConstIterator>(xCollection, typename TCollection::ConstIterator::CategoryType());
    TestIteratorCatagory<typename TCollection::Iterator>(xCollection, typename TCollection::Iterator::CategoryType());
}
// match: 0x012B7E50
template <typename TCollection, typename TKey> template <typename TIterator>
void Asura_UnitTest_Collection<TCollection, TKey>::TestIteratorCatagory(TCollection &xCollection, Asura_IteratorTag_Forward)
{










    TIterator xBegin(xCollection.GetBegin());
    TIterator xEnd(xCollection.GetEnd());


    {
        TIterator xIt(xBegin);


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
        TIterator xIt(xBegin);

        unsigned int uPosition = 0;

        for (; xIt.IsIterating(); xIt++, uPosition++) {}


        ASURA_UNITTEST_CHECK(uPosition == xCollection.GetSize());

        ASURA_UNITTEST_CHECK(!xIt.IsIterating());
        ASURA_UNITTEST_CHECK(xIt.IsDone());


        ASURA_UNITTEST_CHECK(xIt != xBegin);
        ASURA_UNITTEST_CHECK(xIt == xEnd);
    }


    {
        TIterator xIt(xBegin);

        unsigned int uPosition = 0;

        for (; xIt.IsIterating(); xIt.Next(), uPosition++) {}


        ASURA_UNITTEST_CHECK(uPosition == xCollection.GetSize());

        ASURA_UNITTEST_CHECK(!xIt.IsIterating());
        ASURA_UNITTEST_CHECK(xIt.IsDone());


        ASURA_UNITTEST_CHECK(xIt != xBegin);
        ASURA_UNITTEST_CHECK(xIt == xEnd);
    }
}

// match: 0x01297460
template <typename TCollection, typename TKey> template <typename TIterator>
void Asura_UnitTest_Collection<TCollection, TKey>::TestIteratorCatagory(TCollection &xCollection, Asura_IteratorTag_Bidirectional)
{










    TestIteratorCatagory<TIterator>(xCollection, Asura_IteratorTag_Forward());


    TIterator xBegin(xCollection.GetBegin());
    TIterator xEnd(xCollection.GetEnd());


    {
        TIterator xIt(xEnd);

        ASURA_UNITTEST_CHECK(!xIt.IsIterating());

        --xIt;

        ASURA_UNITTEST_CHECK(xIt.IsIterating());

        unsigned int uCount = 0;

        for (; xIt.IsIterating(); --xIt, uCount++) {}


        ASURA_UNITTEST_CHECK(uCount == xCollection.GetSize());
    }


    {
        TIterator xIt(xEnd);

        ASURA_UNITTEST_CHECK(!xIt.IsIterating());

        xIt--;

        ASURA_UNITTEST_CHECK(xIt.IsIterating());

        unsigned int uCount = 0;

        for (; xIt.IsIterating(); xIt--, uCount++) {}


        ASURA_UNITTEST_CHECK(uCount == xCollection.GetSize());
    }


    {
        TIterator xIt(xEnd);

        ASURA_UNITTEST_CHECK(!xIt.IsIterating());

        xIt.Previous();

        ASURA_UNITTEST_CHECK(xIt.IsIterating());

        unsigned int uCount = 0;

        for (; xIt.IsIterating(); xIt.Previous(), uCount++) {}


        ASURA_UNITTEST_CHECK(uCount == xCollection.GetSize());
    }
}

// match: 0x0129BA00
template <typename TCollection, typename TKey> template <typename TIterator>
void Asura_UnitTest_Collection<TCollection, TKey>::TestIteratorCatagory(TCollection &xCollection, Asura_IteratorTag_RandomAccess)
{












    TestIteratorCatagory<TIterator>(xCollection, Asura_IteratorTag_Bidirectional());

    TIterator xBegin(xCollection.GetBegin());
    TIterator xEnd(xCollection.GetEnd());


    ASURA_UNITTEST_CHECK(xEnd - xBegin == static_cast< int >( xCollection.GetSize() ));
    ASURA_UNITTEST_CHECK(xBegin - xEnd == -static_cast< int >( xCollection.GetSize() ));



    for (int iPosition = 0; iPosition < static_cast<int>(xCollection.GetSize()); iPosition++)
    {
        TIterator xIt(xBegin + iPosition);


        ASURA_UNITTEST_CHECK(xIt.IsIterating());


        ASURA_UNITTEST_CHECK(( xIt - xBegin ) == iPosition);
        ASURA_UNITTEST_CHECK(( xIt - xEnd ) == ( iPosition - static_cast< int >( xCollection.GetSize() ) ));
    }




    for (int iPosition = 0; iPosition < static_cast<int>(xCollection.GetSize()); iPosition++)
    {
        TIterator xIt(xEnd - (static_cast<int>(xCollection.GetSize()) - iPosition));


        ASURA_UNITTEST_CHECK(xIt.IsIterating());


        ASURA_UNITTEST_CHECK(( xIt - xBegin ) == iPosition);
        ASURA_UNITTEST_CHECK(( xIt - xEnd ) == ( iPosition - static_cast< int >( xCollection.GetSize() ) ));
    }




    for (int iPosition = 0; iPosition < static_cast<int>(xCollection.GetSize()); iPosition++)
    {
        TIterator xIt(xBegin);

        xIt += iPosition;


        ASURA_UNITTEST_CHECK(xIt.IsIterating());


        ASURA_UNITTEST_CHECK(( xIt - xBegin ) == iPosition);
        ASURA_UNITTEST_CHECK(( xIt - xEnd ) == ( iPosition - static_cast< int >( xCollection.GetSize() ) ));
    }




    for (int iPosition = 0; iPosition < static_cast<int>(xCollection.GetSize()); iPosition++)
    {
        TIterator xIt(xEnd);

        xIt -= static_cast<int>(xCollection.GetSize()) - iPosition;


        ASURA_UNITTEST_CHECK(xIt.IsIterating());


        ASURA_UNITTEST_CHECK(( xIt - xBegin ) == iPosition);
        ASURA_UNITTEST_CHECK(( xIt - xEnd ) == ( iPosition - static_cast< int >( xCollection.GetSize() ) ));
    }
}




































// match: 0x01267330
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestGetFrontAndBack(TCollection &xCollection)
{

    InitialiseFull(xCollection);


    const Asura_String *pxFront = xCollection.GetFront();
    const Asura_String *pxBack = xCollection.GetBack();

    ASURA_UNITTEST_CHECK(pxFront != NULL);
    if (pxFront != NULL)
    {
        const char *szFront = m_xGetExpectedString(0);

        ASURA_UNITTEST_CHECK(*pxFront == szFront);
    }

    ASURA_UNITTEST_CHECK(pxBack != NULL);
    if (pxBack != NULL)
    {
        const char *szBack = m_xGetExpectedString(g_uTotalNumbers - 1);

        ASURA_UNITTEST_CHECK(*pxBack == szBack);
    }

}



// match: 0x012676D0
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestErase(TCollection &xCollection)
{
    const unsigned int uNumToErase = 5;
    unsigned int auIndicesToErase[uNumToErase];


    InitialiseFull(xCollection);


    for (unsigned int u = 0; u < uNumToErase; )
    {
        const unsigned int uIndex = Asura_Random::GetIntU(0, g_uTotalNumbers - 1);
        bool bAddIndex = true;


        for (unsigned int v = 0; bAddIndex && v < u; v++)
        {
            if (auIndicesToErase[v] == uIndex)
            {
                bAddIndex = false;
            }
        }


        if (bAddIndex)
        {
            const bool bErased = m_xErase(xCollection, uIndex);

            ASURA_UNITTEST_CHECK(bErased);
            auIndicesToErase[u] = uIndex;
            u++;
        }
    }




    for (unsigned int u = 0; u < g_uTotalNumbers; u++)
    {
        bool bCheckThisIndex = true;



        for (unsigned int v = 0; bCheckThisIndex && v < uNumToErase; v++)
        {
            if (u == auIndicesToErase[v])
            {
                bCheckThisIndex = false;
            }
        }


        if (bCheckThisIndex)
        {
            typename TCollection::ConstIterator xIterator(m_xFindIterator(xCollection, u));

            ASURA_UNITTEST_CHECK(xIterator.IsValid());
        }
    }


    {

        const bool bErased = m_xErase(xCollection, g_uTotalNumbers);

        ASURA_UNITTEST_CHECK(!bErased);
    }
}



// match: 0x01267B10
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestInsert(TCollection &xCollection)
{

    InitialiseEmpty(xCollection);


    for (unsigned int u = 0; u < g_uTotalNumbers; u++)
    {
        ASURA_UNITTEST_CHECK(m_xInsert(xCollection, u));
    }


    for (unsigned int u = 0; u < g_uTotalNumbers; u++)
    {
        typename TCollection::ConstIterator xIterator(m_xFindIterator(xCollection, u));

        ASURA_UNITTEST_CHECK(xIterator.IsValid());
    }
}



// match: 0x01267D80
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestInsertReturningIterator(TCollection &xCollection)
{

    InitialiseEmpty(xCollection);


    for (unsigned int u = 0; u < g_uTotalNumbers; u++)
    {
        typename TCollection::ConstIterator xIterator(m_xInsertReturningIterator(xCollection, u));

        ASURA_UNITTEST_CHECK(xIterator.IsValid());
    }


    for (unsigned int u = 0; u < g_uTotalNumbers; u++)
    {
        typename TCollection::ConstIterator xIterator(m_xFindIterator(xCollection, u));

        ASURA_UNITTEST_CHECK(xIterator.IsValid());
    }
}



// match: 0x01268020
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestFind(TCollection &xCollection)
{

    InitialiseFull(xCollection);


    {
        const unsigned int uIndex = 0;
        typename TCollection::Iterator xIterator = m_xFindIterator(xCollection, uIndex);
        const Asura_String &xData = xIterator.GetData();
        const char *szString = m_xGetExpectedString(uIndex);

        ASURA_UNITTEST_CHECK(xIterator.IsIterating());
        ASURA_UNITTEST_CHECK(xData == szString);
    }


    {
        const unsigned int uIndex = g_uTotalNumbers - 1;
        typename TCollection::Iterator xIterator = m_xFindIterator(xCollection, uIndex);
        const Asura_String &xData = xIterator.GetData();
        const char *szString = m_xGetExpectedString(uIndex);

        ASURA_UNITTEST_CHECK(xIterator.IsIterating());
        ASURA_UNITTEST_CHECK(xData == szString);
    }


    for (unsigned int u = 0; u < g_uTotalNumbers; u++)
    {
        const unsigned int uIndex = Asura_Random::GetIntU(0, g_uTotalNumbers - 1);
        typename TCollection::Iterator xIterator = m_xFindIterator(xCollection, uIndex);
        const Asura_String &xData = xIterator.GetData();
        const char *szString = m_xGetExpectedString(uIndex);

        ASURA_UNITTEST_CHECK(xIterator.IsIterating());
        ASURA_UNITTEST_CHECK(xData == szString);
    }


    {
        const unsigned int uIndex = g_uTotalNumbers;
        typename TCollection::Iterator xIterator = m_xFindIterator(xCollection, uIndex);

        ASURA_UNITTEST_CHECK(xIterator.IsDone());
    }
}



// match: 0x012686F0
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestPushPop(TCollection &xCollection)
{
    const unsigned int uHalfTotalNumbers = g_uTotalNumbers / 2;


    InitialiseEmpty(xCollection);


    for (int i = uHalfTotalNumbers - 1; i > -1; i--)
    {
        ASURA_UNITTEST_CHECK(xCollection.PushFront(Asura_String(g_aszNumberStrings[i])));
    }
    for (unsigned int u = uHalfTotalNumbers; u < g_uTotalNumbers; u++)
    {
        ASURA_UNITTEST_CHECK(xCollection.PushBack(Asura_String(g_aszNumberStrings[u])));
    }
    ASURA_UNITTEST_CHECK(xCollection.GetSize() == g_uTotalNumbers);


    unsigned int u = 0;
    for (typename TCollection::ConstIterator xIt(xCollection.GetBegin()); xIt.IsIterating(); xIt.Next())
    {
        const Asura_String &xData = xIt.GetData();
        const char *szString = m_xGetExpectedString(u);

        ASURA_UNITTEST_CHECK(xData == szString);
        ASURA_UNITTEST_CHECK(xCollection.FindIterator(xData).GetData() == xData);
        u++;
    }
}




// match: 0x01266780
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestSerialisation(TCollection &xCollection, const bool bPreserveOrder)
{

    xCollection.Clear();

    TCollection xNewCollection(xCollection);
    unsigned char ucBuffer[1024];
    Asura_Chunk_Memory_Stream xWriteStream(sizeof(ucBuffer), ucBuffer);
    Asura_Chunk_Memory_Stream xReadStream(sizeof(ucBuffer), ucBuffer);


    InitialiseFull(xCollection);





    Asura_CollectionHelper_Serialisation::WriteToChunkStream(xCollection, xWriteStream);
    Asura_CollectionHelper_Serialisation::ReadFromChunkStream(xNewCollection, xReadStream);

    ASURA_UNITTEST_CHECK(xCollection.GetSize() == xNewCollection.GetSize());


    if (bPreserveOrder)
    {
        typename TCollection::ConstIterator xIterator(xCollection.GetBegin());
        typename TCollection::ConstIterator xNewIterator(xNewCollection.GetBegin());

        while (xIterator.IsIterating() && xNewIterator.IsIterating())
        {
            ASURA_UNITTEST_CHECK(xIterator.GetData() == xNewIterator.GetData());

            xIterator.Next();
            xNewIterator.Next();
        }

        ASURA_UNITTEST_CHECK(xIterator.IsDone() == xNewIterator.IsDone());
    }
    else
    {
        Asura_String axDataWritten[g_uTotalNumbers];
        Asura_String axDataRead[g_uTotalNumbers];
        const unsigned int uNumItemsWritten = FillDataUsingIterator<typename TCollection::ConstIterator>(xCollection, axDataWritten, true);
        const unsigned int uNumItemsRead = FillDataUsingIterator<typename TCollection::ConstIterator>(xCollection, axDataRead, true);


        if (uNumItemsWritten == uNumItemsRead)
        {

            for (unsigned int u = 0; u < uNumItemsWritten; u++)
            {
                ASURA_UNITTEST_CHECK(axDataWritten[u] == axDataRead[u]);
            }
        }
        else
        {
            m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, __FILE__, __LINE__, "Mismatch between data written and that read back in during collection unit-test"));
            __debugbreak();
            return;
        }
    }
}











// match: 0x01268C40
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestAlgorithmSort(TCollection &xCollection)
{
    unsigned int uIndex = 0;


    InitialiseFull(xCollection);


    Asura_CollectionHelper_Algorithms::Sort(xCollection.GetBegin(), xCollection.GetEnd());


    for (typename TCollection::Iterator xIterator = xCollection.GetBegin(); xIterator.IsIterating(); xIterator.Next())
    {
        const unsigned int uStringIndex = g_auSortedStringIndices[uIndex++];

        ASURA_UNITTEST_CHECK(xIterator.GetData() == g_aszNumberStrings[uStringIndex]);
    }
}



// match: 0x01268E20
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestCopy(TCollection &xCollection)
{

    InitialiseFull(xCollection);


    {
        TCollection xCopiedCollection(xCollection);
        typename TCollection::ConstIterator xIterator(xCollection.GetBegin());
        typename TCollection::ConstIterator xCopiedIterator(xCopiedCollection.GetBegin());


        ASURA_UNITTEST_CHECK(xCopiedCollection.GetSize() == xCollection.GetSize());

        while (xIterator.IsIterating() && xCopiedIterator.IsIterating())
        {
            ASURA_UNITTEST_CHECK(xCopiedIterator.GetData() == xIterator.GetData());

            xIterator.Next();
            xCopiedIterator.Next();
        }
    }


    {
        TCollection xCopiedCollection;


        xCopiedCollection = xCollection;


        ASURA_UNITTEST_CHECK(xCopiedCollection.GetSize() == xCollection.GetSize());

        {
            typename TCollection::ConstIterator xIterator(xCollection.GetBegin());
            typename TCollection::ConstIterator xCopiedIterator(xCopiedCollection.GetBegin());

            while (xIterator.IsIterating() && xCopiedIterator.IsIterating())
            {
                ASURA_UNITTEST_CHECK(xCopiedIterator.GetData() == xIterator.GetData());
                xIterator.Next();
                xCopiedIterator.Next();
            }
        }
    }
}

// match: 0x01271CC0
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestUnion()
{
    {
        int aiInt1[] = { 1, 3, 5, 7, 9, 11 };
        int aiInt2[] = { 1, 1, 2, 3, 5, 8, 13 };
        int aiIntRes[] = { 1, 1, 2, 3, 5, 7, 8, 9, 11, 13 };

        const int iNumInt1 = sizeof(aiInt1) / sizeof(aiInt1[0]);
        const int iNumInt2 = sizeof(aiInt2) / sizeof(aiInt2[0]);
        const int iNumIntRes = sizeof(aiIntRes) / sizeof(aiIntRes[0]);

        Asura_Collection_Vector<int> xIntCol1(iNumInt1);
        for (int i = 0; i < iNumInt1; ++i)
        {
            xIntCol1.PushBack(aiInt1[i]);
        }
        Asura_Collection_Vector<int> xIntCol2(iNumInt2);
        for (int i = 0; i < iNumInt2; ++i)
        {
            xIntCol2.PushBack(aiInt2[i]);
        }
        Asura_Collection_Vector<int> xIntExpRes(iNumIntRes);
        for (int i = 0; i < iNumIntRes; ++i)
        {
            xIntExpRes.PushBack(aiIntRes[i]);
        }
        Asura_Collection_Vector<int> xIntRes(iNumIntRes);





        Asura_CollectionHelper_Algorithms::Union_Sorted(xIntCol1.GetBegin(), xIntCol1.GetEnd(), xIntCol2.GetBegin(), xIntCol2.GetEnd(), xIntRes);

        ASURA_UNITTEST_CHECK(
            xIntExpRes.GetSize() == xIntRes.GetSize() &&
            Asura_CollectionHelper_Algorithms::Equal( xIntExpRes.GetBegin(), xIntExpRes.GetEnd(), xIntRes.GetBegin() )
        );
    }

    const char *acChar1[] = { "a", "b", "B", "B", "f", "H" };
    const char *acChar2[] = { "A", "B", "b", "C", "D", "F", "F", "h", "h" };
    const char *acCharRes[] = { "a", "b", "B", "B", "C", "D", "f", "F", "H", "h" };

    const char iNumChar1 = sizeof(acChar1) / sizeof(acChar1[0]);
    const char iNumChar2 = sizeof(acChar2) / sizeof(acChar2[0]);
    const char iNumCharRes = sizeof(acCharRes) / sizeof(acCharRes[0]);

    Asura_Collection_Vector<const char *> xCharCol1(iNumChar1);
    for (int i = 0; i < iNumChar1; ++i)
    {
        xCharCol1.PushBack(acChar1[i]);
    }
    Asura_Collection_Vector<const char *> xCharCol2(iNumChar2);
    for (int i = 0; i < iNumChar2; ++i)
    {
        xCharCol2.PushBack(acChar2[i]);
    }
    Asura_Collection_Vector<const char *> xCharExpRes(iNumCharRes);
    for (int i = 0; i < iNumCharRes; ++i)
    {
        xCharExpRes.PushBack(acCharRes[i]);
    }
    Asura_Collection_Vector<const char *> xCharRes(iNumCharRes);






    Asura_CollectionHelper_Algorithms::Union_Sorted(xCharCol1.GetBegin(), xCharCol1.GetEnd(), xCharCol2.GetBegin(), xCharCol2.GetEnd(), xCharRes, Asura_GeneralPurposeFunctors::String_LessThan<const char *, true>());

    Asura_GeneralPurposeFunctors::String_Equal<const char *, false> xCmp;
    ASURA_UNITTEST_CHECK(
        xCharExpRes.GetSize() == xCharRes.GetSize() &&
        Asura_CollectionHelper_Algorithms::Equal( xCharExpRes.GetBegin(), xCharExpRes.GetEnd(), xCharRes.GetBegin(),
        xCmp )
    );
}
// match: 0x012726E0
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestIncludes()
{
    int aiInt1[] = { 1, 3, 5, 7, 9, 11 };
    int aiInt2[] = { 1, 1, 2, 3, 3, 5, 8, 13 };
    int aiInt3[] = { 1, 3, 3 };
    int aiInt4[] = { 5, 7, 9 };
    int aiInt5[] = { 5, 7, 19 };
    int aiInt6[] = { 2, 3, 8 };

    const int iNumInt1 = sizeof(aiInt1) / sizeof(aiInt1[0]);
    const int iNumInt2 = sizeof(aiInt2) / sizeof(aiInt2[0]);
    const int iNumInt3 = sizeof(aiInt3) / sizeof(aiInt3[0]);
    const int iNumInt4 = sizeof(aiInt4) / sizeof(aiInt4[0]);
    const int iNumInt5 = sizeof(aiInt5) / sizeof(aiInt5[0]);
    const int iNumInt6 = sizeof(aiInt6) / sizeof(aiInt6[0]);

    Asura_Collection_Vector<int> xIntCol1(iNumInt1);
    for (int i = 0; i < iNumInt1; ++i)
    {
        xIntCol1.PushBack(aiInt1[i]);
    }
    Asura_Collection_Vector<int> xIntCol2(iNumInt2);
    for (int i = 0; i < iNumInt2; ++i)
    {
        xIntCol2.PushBack(aiInt2[i]);
    }
    Asura_Collection_Vector<int> xIntCol3(iNumInt3);
    for (int i = 0; i < iNumInt3; ++i)
    {
        xIntCol3.PushBack(aiInt3[i]);
    }
    Asura_Collection_Vector<int> xIntCol4(iNumInt4);
    for (int i = 0; i < iNumInt4; ++i)
    {
        xIntCol4.PushBack(aiInt4[i]);
    }
    Asura_Collection_Vector<int> xIntCol5(iNumInt5);
    for (int i = 0; i < iNumInt5; ++i)
    {
        xIntCol5.PushBack(aiInt5[i]);
    }
    Asura_Collection_Vector<int> xIntCol6(iNumInt6);
    for (int i = 0; i < iNumInt6; ++i)
    {
        xIntCol6.PushBack(aiInt6[i]);
    }

    ASURA_UNITTEST_CHECK(
        Asura_CollectionHelper_Algorithms::Includes_Sorted( xIntCol1.GetBegin(), xIntCol1.GetEnd(), xIntCol3.GetBegin(), xIntCol3.GetEnd() ) == false
    );

    ASURA_UNITTEST_CHECK(
        Asura_CollectionHelper_Algorithms::Includes_Sorted( xIntCol2.GetBegin(), xIntCol2.GetEnd(), xIntCol3.GetBegin(), xIntCol3.GetEnd() ) == true
    );

    ASURA_UNITTEST_CHECK(
        Asura_CollectionHelper_Algorithms::Includes_Sorted( xIntCol1.GetBegin(), xIntCol1.GetEnd(), xIntCol4.GetBegin(), xIntCol4.GetEnd() ) == true
    );

    ASURA_UNITTEST_CHECK(
        Asura_CollectionHelper_Algorithms::Includes_Sorted( xIntCol2.GetBegin(), xIntCol2.GetEnd(), xIntCol4.GetBegin(), xIntCol4.GetEnd() ) == false
    );

    ASURA_UNITTEST_CHECK(
        Asura_CollectionHelper_Algorithms::Includes_Sorted( xIntCol1.GetBegin(), xIntCol1.GetEnd(), xIntCol5.GetBegin(), xIntCol5.GetEnd() ) == false
    );

    ASURA_UNITTEST_CHECK(
        Asura_CollectionHelper_Algorithms::Includes_Sorted( xIntCol2.GetBegin(), xIntCol2.GetEnd(), xIntCol5.GetBegin(), xIntCol5.GetEnd() ) == false
    );

    ASURA_UNITTEST_CHECK(
        Asura_CollectionHelper_Algorithms::Includes_Sorted( xIntCol1.GetBegin(), xIntCol1.GetEnd(), xIntCol6.GetBegin(), xIntCol6.GetEnd() ) == false
    );

    ASURA_UNITTEST_CHECK(
        Asura_CollectionHelper_Algorithms::Includes_Sorted( xIntCol2.GetBegin(), xIntCol2.GetEnd(), xIntCol6.GetBegin(), xIntCol6.GetEnd() ) == true
    );
}
// match: 0x01245FF0
int AddOne(int i) { return i + 1; }
// match: 0x01269390
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestSwap(TCollection &xCollection)
{

    InitialiseFull(xCollection);


    {
        typename TCollection::Iterator xItrA = xCollection.GetBegin();
        typename TCollection::Iterator xItrB = xCollection.GetBegin();
        ++xItrB;

        Asura_String xDataA(xItrA.GetData());
        Asura_String xDataB(xItrB.GetData());

        typename TCollection::Iterator xItrACopy(xItrA);
        typename TCollection::Iterator xItrBCopy(xItrB);

        Asura_String xDataACopy(xDataA);
        Asura_String xDataBCopy(xDataB);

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
        typename TCollection::Iterator xItrA = xCollection.GetBegin();
        typename TCollection::Iterator xItrB = xCollection.GetBegin();
        ++xItrB;

        Asura_String xDataA(xItrA.GetData());
        Asura_String xDataB(xItrB.GetData());

        typename TCollection::Iterator xItrACopy(xItrA);
        typename TCollection::Iterator xItrBCopy(xItrB);

        ASURA_UNITTEST_CHECK(xItrACopy == xItrA);
        ASURA_UNITTEST_CHECK(xItrBCopy == xItrB);

        Asura_Maths::Swap(xItrACopy.GetData(), xItrBCopy.GetData());


        ASURA_UNITTEST_CHECK(xItrACopy == xItrA);
        ASURA_UNITTEST_CHECK(xItrBCopy == xItrB);


        ASURA_UNITTEST_CHECK(xItrACopy.GetData() == xDataB);
        ASURA_UNITTEST_CHECK(xItrBCopy.GetData() == xDataA);

    }


    {
        typename TCollection::Iterator xItrA = xCollection.GetBegin();
        typename TCollection::Iterator xItrB = xCollection.GetBegin();
        ++xItrB;

        Asura_String xDataA(xItrA.GetData());
        Asura_String xDataB(xItrB.GetData());

        typename TCollection::Iterator xItrACopy(xItrA);
        typename TCollection::Iterator xItrBCopy(xItrB);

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
template <typename TCollection, typename TKey>
void Asura_UnitTest_Collection<TCollection, TKey>::TestTransform()
{
    int aiInts[] = { 1, 3, 5, 7, 9, 11 };
    const int iNumInts = sizeof(aiInts) / sizeof(aiInts[0]);

    Asura_Collection_Vector<int> xInput(iNumInts);
    Asura_Collection_Vector<int> xExpectedOutput(iNumInts);
    for (int i = 0; i < iNumInts; ++i)
    {
        xInput.PushBack(aiInts[i]);
        xExpectedOutput.PushBack(aiInts[i] + 1);
    }

    Asura_Collection_Vector<int> xOutput(iNumInts);
    Asura_CollectionHelper_Algorithms::Transform(xInput.GetBegin(), xInput.GetEnd(), xOutput, AddOne);
    ASURA_UNITTEST_CHECK(
        xExpectedOutput.GetSize() == xOutput.GetSize() &&
        Asura_CollectionHelper_Algorithms::Equal( xExpectedOutput.GetBegin(), xExpectedOutput.GetEnd(), xOutput.GetBegin() )
    );
}





// vtable: 0x019A8F48
class CollectionsLinkedListTest : public Asura_UnitTest_Collection<Asura_Collection_LinkedList<Asura_String>, void> {
    typedef Asura_UnitTest_Collection<Asura_Collection_LinkedList<Asura_String>, void> PARENT;
public:
    // match: 0x012DEF60
    CollectionsLinkedListTest() : PARENT("Collections: LinkedList") {} protected: virtual void PerformTest(); }; // match: 0x01246030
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
        // data: 0x019A7648
        static const unsigned int uCAPACITY = 20;
        Asura_Mempool xMempool(16, uCAPACITY, NULL);
        Asura_CollectionHelper_AllocationMemPool xMempoolHelper(xMempool);
        Asura_Collection_LinkedList<unsigned int> xMTList(&xMempoolHelper);


        for (unsigned int u = 0; u < uCAPACITY; ++u)
        {
            ASURA_UNITTEST_CHECK(xMTList.PushBack(Asura_Random::GetIntU()));
        }
        ASURA_UNITTEST_CHECK(xMTList.GetSize() == uCAPACITY);


        ASURA_UNITTEST_CHECK(!xMTList.PushBack(Asura_Random::GetIntU()));
    }

}
// data: 0x01E596C4
static CollectionsLinkedListTest CollectionsLinkedListInstance;






















































// vtable: 0x019A8FC0
class CollectionsVectorTest : public Asura_UnitTest_Collection<Asura_Collection_Vector<Asura_String>, void> {
    typedef Asura_UnitTest_Collection<Asura_Collection_Vector<Asura_String>, void> PARENT;
public:
    // match: 0x012DF460
    CollectionsVectorTest() : PARENT("Collections: Vector") {} protected: virtual void PerformTest(); }; // match: 0x01246960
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
// data: 0x01E59704
static CollectionsVectorTest CollectionsVectorInstance;







































// vtable: 0x019A9030
class CollectionsSortedVectorTest : public Asura_UnitTest_Collection<Asura_Collection_SortedVector<Asura_String, Asura_String, Asura_GeneralPurposeFunctors::LessThan<Asura_String> >, Asura_String> {
    typedef Asura_UnitTest_Collection<Asura_Collection_SortedVector<Asura_String, Asura_String, Asura_GeneralPurposeFunctors::LessThan<Asura_String> >, Asura_String> PARENT;
public:
    // match: 0x012DF960
    CollectionsSortedVectorTest() : PARENT("Collections: SortedVector") {} protected: virtual void PerformTest(); }; // match: 0x01246CE0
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
// data: 0x01E59744
static CollectionsSortedVectorTest CollectionsSortedVectorInstance;




// vtable: 0x019A9068
class CollectionsMultiMapTest : public Asura_UnitTest_Collection<Asura_Collection_MultiMap<unsigned int, Asura_String>, unsigned int> {
    typedef Asura_UnitTest_Collection<Asura_Collection_MultiMap<unsigned int, Asura_String>, unsigned int> PARENT;
public:
    // match: 0x012DFBE0
    CollectionsMultiMapTest() : PARENT("Collections: MultiMap") {} protected: virtual void PerformTest(); }; // match: 0x01246E80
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
// data: 0x01E59764
static CollectionsMultiMapTest CollectionsMultiMapInstance;

































// vtable: 0x019A909C
class CollectionsMapTest : public Asura_UnitTest_Collection<Asura_Collection_Map<unsigned int, Asura_String>, unsigned int> {
    typedef Asura_UnitTest_Collection<Asura_Collection_Map<unsigned int, Asura_String>, unsigned int> PARENT;
public:
    // match: 0x012DFE60
    CollectionsMapTest() : PARENT("Collections: Map") {} protected: virtual void PerformTest(); }; // match: 0x01247080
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
// data: 0x01E59784
static CollectionsMapTest CollectionsMapInstance;

































// vtable: 0x019A90C8
class CollectionsBinaryTreeTest : public Asura_UnitTest_Collection<Asura_Collection_BinaryTree<unsigned int, Asura_String, Asura_GeneralPurposeFunctors::LessThan<unsigned int> >, unsigned int> {
    typedef Asura_UnitTest_Collection<Asura_Collection_BinaryTree<unsigned int, Asura_String, Asura_GeneralPurposeFunctors::LessThan<unsigned int> >, unsigned int> PARENT;
public:
    // match: 0x012E00E0
    CollectionsBinaryTreeTest() : PARENT("Collections: BinaryTree") {} protected: virtual void PerformTest(); }; // match: 0x01247220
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
// data: 0x01E597A4
static CollectionsBinaryTreeTest CollectionsBinaryTreeInstance;























// vtable: 0x019A9140
class CollectionsHashTableTest : public Asura_UnitTest_Collection<Asura_Collection_HashTable<unsigned int, Asura_String, Asura_Default_Hash<unsigned int> >, unsigned int> {
    typedef Asura_UnitTest_Collection<Asura_Collection_HashTable<unsigned int, Asura_String, Asura_Default_Hash<unsigned int> >, unsigned int> PARENT;
public:
    // match: 0x012E05E0
    CollectionsHashTableTest() : PARENT("Collections: HashTable") {} protected: virtual void PerformTest(); }; // match: 0x01247500
void CollectionsHashTableTest::PerformTest() {
    Asura_Collection_HashTable<unsigned int, Asura_String, Asura_Default_Hash<unsigned int> > xCollection;


    TestClear(xCollection);
    TestInsert(xCollection);
    TestInsertReturningIterator(xCollection);
    TestIterators(xCollection);
    TestErase(xCollection);
    TestFind(xCollection);
    TestCopy(xCollection);


    TestSerialisation(xCollection, false);
}
// data: 0x01E597E4
static CollectionsHashTableTest CollectionsHashTableInstance;
