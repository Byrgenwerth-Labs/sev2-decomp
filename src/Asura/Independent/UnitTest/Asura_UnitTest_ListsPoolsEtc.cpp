#include "UnitTest/Asura_UnitTest.h"
#include "Collections/Deprecated/Asura_LinkList.h"
#include "Collections/Deprecated/Asura_RingBuffer.h"
#include "Collections/Deprecated/Asura_TemplateTree.h"
// data: 0x01E59D58
bool evilg_Asura_UnitTest_ListsPoolsEtc;
// vtable: 0x019A9634
class LinkListGeneralTestsTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
    // match: 0x012EF0C0
    LinkListGeneralTestsTest() : PARENT("LinkList: GeneralTests") {}
protected: virtual void PerformTest(); };
// vtable: 0x019A965C
class Asura_RingBufferGeneralTestsTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
    // match: 0x012EF210
    Asura_RingBufferGeneralTestsTest() : PARENT("Asura_RingBuffer: GeneralTests") {}
protected: virtual void PerformTest(); };
// vtable: 0x019A9690
class TemplateTreeGeneralTestsTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
    // match: 0x012EF360
    TemplateTreeGeneralTestsTest() : PARENT("TemplateTree: GeneralTests") {}
protected: virtual void PerformTest(); };
// vtable: 0x019A96BC
class TemplateTreeCompFuncGeneralTestsTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
    // match: 0x012EF4B0
    TemplateTreeCompFuncGeneralTestsTest() : PARENT("TemplateTreeCompFunc: GeneralTests") {}
protected: virtual void PerformTest(); };

// match: 0x012E82B0
static int IncreasingSort(const int &iOne, const int &iTwo) {
    if (iOne < iTwo)
    {
        return -1;
    }
    else if (iTwo < iOne)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
// match: 0x012E5810
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void LinkListGeneralTestsTest::PerformTest() {

    Asura_LinkList<int> xList;
    ASURA_UNITTEST_CHECK_EQUAL(0, xList.Size());

    xList.Push_Back(1);

    ASURA_UNITTEST_CHECK_EQUAL(1, xList.Size());
    ASURA_UNITTEST_CHECK(xList.Front() == xList.Back());

    xList.Push_Back(2);

    ASURA_UNITTEST_CHECK_EQUAL(2, xList.Size());
    ASURA_UNITTEST_CHECK(2 == xList.Back()->Data());
    ASURA_UNITTEST_CHECK(1 == xList.Front()->Data());

    Asura_ListElt<int> *pxElement = xList.Find(2);
    ASURA_UNITTEST_CHECK(pxElement);

    xList.Insert_After(pxElement, 3);
    ASURA_UNITTEST_CHECK_EQUAL(3, xList.Size());
    ASURA_UNITTEST_CHECK(3 == xList.Back()->Data());
    ASURA_UNITTEST_CHECK(1 == xList.Front()->Data());

    xList.Push_Back(4);
    ASURA_UNITTEST_CHECK_EQUAL(4, xList.Size());
    ASURA_UNITTEST_CHECK(4 == xList.Back()->Data());
    ASURA_UNITTEST_CHECK(1 == xList.Front()->Data());


    xList.Clear();

    ASURA_UNITTEST_CHECK_EQUAL(0, xList.Size());

    pxElement = xList.Find(2);
    ASURA_UNITTEST_CHECK(!pxElement);


    xList.Push_Front(4);

    ASURA_UNITTEST_CHECK_EQUAL(1, xList.Size());
    ASURA_UNITTEST_CHECK(xList.Front() == xList.Back());

    xList.Push_Front(3);
    ASURA_UNITTEST_CHECK_EQUAL(2, xList.Size());
    ASURA_UNITTEST_CHECK(4 == xList.Back()->Data());
    ASURA_UNITTEST_CHECK(3 == xList.Front()->Data());

    pxElement = xList.Find(3);
    ASURA_UNITTEST_CHECK(pxElement);

    xList.Insert_Before(pxElement, 2);
    ASURA_UNITTEST_CHECK_EQUAL(3, xList.Size());
    ASURA_UNITTEST_CHECK(4 == xList.Back()->Data());
    ASURA_UNITTEST_CHECK(2 == xList.Front()->Data());

    xList.Push_Front(1);
    ASURA_UNITTEST_CHECK_EQUAL(4, xList.Size());
    ASURA_UNITTEST_CHECK(4 == xList.Back()->Data());
    ASURA_UNITTEST_CHECK(1 == xList.Front()->Data());


    xList.Clear();
    ASURA_UNITTEST_CHECK_EQUAL(0, xList.Size());

    xList.Push_Front(1);
    xList.Push_Back(4);

    pxElement = xList.Find(1);
    ASURA_UNITTEST_CHECK(pxElement);

    xList.Insert_After(pxElement, 3);

    pxElement = xList.Find(3);
    ASURA_UNITTEST_CHECK(pxElement);

    xList.Insert_Before(pxElement, 2);

    ASURA_UNITTEST_CHECK_EQUAL(1, xList.Front()->Data());
    ASURA_UNITTEST_CHECK_EQUAL(2, xList.Front()->Next()->Data());
    ASURA_UNITTEST_CHECK_EQUAL(3, xList.Front()->Next()->Next()->Data());
    ASURA_UNITTEST_CHECK_EQUAL(4, xList.Front()->Next()->Next()->Next()->Data());
    ASURA_UNITTEST_CHECK_EQUAL(4, xList.Back()->Data());
    ASURA_UNITTEST_CHECK_EQUAL(3, xList.Back()->Prev()->Data());
    ASURA_UNITTEST_CHECK_EQUAL(2, xList.Back()->Prev()->Prev()->Data());
    ASURA_UNITTEST_CHECK_EQUAL(1, xList.Back()->Prev()->Prev()->Prev()->Data());


    xList.PopFront();
    ASURA_UNITTEST_CHECK_EQUAL(2, xList.Front()->Data());
    xList.PopBack();
    ASURA_UNITTEST_CHECK_EQUAL(3, xList.Back()->Data());

    xList.PopBack();
    ASURA_UNITTEST_CHECK_EQUAL(2, xList.Front()->Data());
    ASURA_UNITTEST_CHECK_EQUAL(2, xList.Back()->Data());
    xList.PopBack();
    ASURA_UNITTEST_CHECK_EQUAL(0, xList.Size());

    xList.Push_Front(2);
    xList.Push_Front(1);
    xList.PopFront();
    ASURA_UNITTEST_CHECK_EQUAL(2, xList.Front()->Data());
    ASURA_UNITTEST_CHECK_EQUAL(2, xList.Back()->Data());
    xList.PopFront();
    ASURA_UNITTEST_CHECK_EQUAL(0, xList.Size());


    xList.Insert(0, IncreasingSort);
    xList.Insert(0, IncreasingSort);
    xList.Insert(0, IncreasingSort);
    for (int i = 0; i < 10; ++i)
    {
        xList.Insert(Asura_Random::GetInt(), IncreasingSort);
    }
    pxElement = xList.Front();
    int iOne = pxElement->Data();
    pxElement = pxElement->Next();
    while (pxElement)
    {
        int iTwo = pxElement->Data();
        ASURA_UNITTEST_CHECK(iOne <= iTwo);
        iOne = iTwo;
        pxElement = pxElement->Next();
    }
    ASURA_UNITTEST_CHECK_EQUAL(13, xList.Size());
    xList.Clear();
}

// match: 0x012E83C0
void Asura_RingBufferGeneralTestsTest::PerformTest() {

    const unsigned int uRING_BUFFER_SIZE = 2048;
    const unsigned int uBUFFERSIZE = 1024;
    const unsigned int uNUMTESTS = 2048;

    unsigned int auDataLengths[uNUMTESTS];
    auDataLengths[0] = uBUFFERSIZE;
    auDataLengths[1] = uBUFFERSIZE / 2;
    auDataLengths[2] = uBUFFERSIZE;
    auDataLengths[3] = uBUFFERSIZE / 3;
    auDataLengths[4] = 1;
    auDataLengths[5] = uBUFFERSIZE / 2 - 1;
    auDataLengths[6] = uBUFFERSIZE / 2;
    auDataLengths[7] = uBUFFERSIZE / 2;
    Asura_RandomGenerator xRandom(13031974);
    for (unsigned int u = 8; u < uNUMTESTS; ++u)
    {
        auDataLengths[u] = xRandom.GetIntU(1, uBUFFERSIZE);
    }


    unsigned int uCummulativeDataLength = 0;
    unsigned int uTestIndOnFirstFillUp = 0;
    for (unsigned int u = 0; u < uNUMTESTS; ++u)
    {
        uCummulativeDataLength += auDataLengths[u];
        if (uCummulativeDataLength >= uRING_BUFFER_SIZE)
        {
            uTestIndOnFirstFillUp = u + 1;
            break;
        }
    }




    unsigned int auTestOffsets[uNUMTESTS];
    auTestOffsets[0] = auDataLengths[0] % uRING_BUFFER_SIZE;
    for (unsigned int u = 1; u < uNUMTESTS; ++u)
    {
        auTestOffsets[u] = (auTestOffsets[u - 1] + auDataLengths[u]) % uRING_BUFFER_SIZE;
    }

    unsigned int uTestWritten = 0;
    unsigned int uDataWritten = 0;
    unsigned int uTestRead = 0;


    unsigned int uUnusedCount = uRING_BUFFER_SIZE;



    unsigned int auPostWriteRemainderDataLengths[uNUMTESTS];
    Asura_Mem::Set(auPostWriteRemainderDataLengths, 0, sizeof(auPostWriteRemainderDataLengths));





    do
    {
        if (uTestWritten < uNUMTESTS)
        {
            unsigned int uCurrentTestDataLength = auDataLengths[uTestWritten];
            unsigned int uDataToWrite = Asura_Maths::Min(uCurrentTestDataLength - uDataWritten, uUnusedCount);

            while (uDataToWrite != 0 && uUnusedCount >= uDataToWrite && uTestWritten < uNUMTESTS)
            {
                uUnusedCount -= uDataToWrite;
                uDataWritten += uDataToWrite;
                if (uDataWritten == uCurrentTestDataLength)
                {
                    ++uTestWritten;
                    uCurrentTestDataLength = auDataLengths[uTestWritten];
                    uDataWritten = 0;
                    uDataToWrite = Asura_Maths::Min(uCurrentTestDataLength - uDataWritten, uUnusedCount);
                }
                else
                {
                    auPostWriteRemainderDataLengths[uTestWritten] = uCurrentTestDataLength - uDataWritten;
                }
            }
        }



        while (uTestWritten > uTestRead)
        {
            const unsigned int uDataLength = auDataLengths[uTestRead];
            uUnusedCount += uDataLength;
            ++uTestRead;
        }
    }
    while (uTestRead < uNUMTESTS);


    unsigned int uLastTestFillCount = auDataLengths[uNUMTESTS - 1];
    if (auPostWriteRemainderDataLengths[uNUMTESTS - 1] == 0)
    {
        int iTestInd = uNUMTESTS - 2;
        while (iTestInd >= 0 && auPostWriteRemainderDataLengths[iTestInd] == 0)
        {
            uLastTestFillCount += auDataLengths[iTestInd];
            --iTestInd;
        }

        if (iTestInd >= 0 && auPostWriteRemainderDataLengths[iTestInd] != 0)
        {
            uLastTestFillCount += auDataLengths[iTestInd];
        }
    }



    const char *pcReadOnlyBuffer;
    {
        static char g_acBuffer[uBUFFERSIZE];
        for (unsigned int u = 0; u < uBUFFERSIZE; ++u)
        {
            g_acBuffer[u] = static_cast<char>(u & 0xFF);
        }
        pcReadOnlyBuffer = g_acBuffer;
    }





    char acTempBuffer[uBUFFERSIZE];
    Asura_RingBuffer<char, 0> xRingBuffer(0, ASURA_ALIGN_8_BYTE);
    xRingBuffer.Create(uRING_BUFFER_SIZE, ASURA_ALIGN_8_BYTE);
    uTestWritten = 0;
    uDataWritten = 0;
    uTestRead = 0;

    do {
        if (uTestWritten < uNUMTESTS) {
            unsigned int uCurrentTestDataLength = auDataLengths[uTestWritten];
            unsigned int uDataToWrite = Asura_Maths::Min(uCurrentTestDataLength - uDataWritten, xRingBuffer.GetUnusedSpace());
            while (uDataToWrite != 0 && xRingBuffer.GetUnusedSpace() >= uDataToWrite && uTestWritten < uNUMTESTS) {
                xRingBuffer.Write(pcReadOnlyBuffer + uDataWritten, uDataToWrite, true);
                uDataWritten += uDataToWrite;
                if (uDataWritten == uCurrentTestDataLength) {
                    if (xRingBuffer.GetWritePos() != auTestOffsets[uTestWritten])
                    {
                        ASURA_UNITTEST_CHECK(false);
                        break;
                    }
                    ++uTestWritten;
                    uCurrentTestDataLength = auDataLengths[uTestWritten];
                    uDataWritten = 0;
                    uDataToWrite = Asura_Maths::Min(uCurrentTestDataLength - uDataWritten, xRingBuffer.GetUnusedSpace());
                }
            }
        }



        if (uTestIndOnFirstFillUp > 0)
        {
            if (uTestWritten < uNUMTESTS)
            {
                if (!xRingBuffer.IsFull())
                {
                    ASURA_UNITTEST_CHECK(false);
                    break;
                }
            }
            else
            {
                if (xRingBuffer.GetCount() != uLastTestFillCount)
                {
                    ASURA_UNITTEST_CHECK(false);
                    break;
                }
            }
        }
        else
        {
            if (xRingBuffer.GetCount() != uLastTestFillCount)
            {
                ASURA_UNITTEST_CHECK(false);
                break;
            }
        }


        while (uTestWritten > uTestRead)
        {
            Asura_Mem::Set(acTempBuffer, 0, sizeof(acTempBuffer));
            const unsigned int uDataLength = auDataLengths[uTestRead];


            for (unsigned int u = 0; u < uDataLength; ++u)
            {
                if (*xRingBuffer.Peek(u) != pcReadOnlyBuffer[u])
                {
                    ASURA_UNITTEST_CHECK(false);
                    break;
                }
            }

            xRingBuffer.Read(acTempBuffer, uDataLength);


            if (xRingBuffer.GetReadPos() != auTestOffsets[uTestRead])
            {
                ASURA_UNITTEST_CHECK(false);
                break;
            }

            for (unsigned int u = 0; u < uDataLength; ++u)
            {
                if (acTempBuffer[u] != pcReadOnlyBuffer[u])
                {
                    ASURA_UNITTEST_CHECK(false);
                    break;
                }
            }
            ++uTestRead;
        }
    }
    while (uTestRead < uNUMTESTS);

    ASURA_UNITTEST_CHECK((xRingBuffer.IsEmpty()));

    xRingBuffer.Reset();

    uTestWritten = 0;
    uDataWritten = 0;
    uTestRead = 0;


    do
    {
        if (uTestWritten < uNUMTESTS)
        {
            unsigned int uCurrentTestDataLength = auDataLengths[uTestWritten];
            unsigned int uDataToWrite = Asura_Maths::Min(uCurrentTestDataLength - uDataWritten, xRingBuffer.GetUnusedSpace());

            while (uDataToWrite != 0 && xRingBuffer.GetUnusedSpace() >= uDataToWrite && uTestWritten < uNUMTESTS)
            {
                xRingBuffer.Write(pcReadOnlyBuffer + uDataWritten, uDataToWrite, true);
                uDataWritten += uDataToWrite;

                if (uDataWritten == uCurrentTestDataLength)
                {


                    if (xRingBuffer.GetWritePos() != auTestOffsets[uTestWritten])
                    {
                        ASURA_UNITTEST_CHECK(false);
                        break;
                    }
                    ++uTestWritten;
                    uCurrentTestDataLength = auDataLengths[uTestWritten];
                    uDataWritten = 0;
                    uDataToWrite = Asura_Maths::Min(uCurrentTestDataLength - uDataWritten, xRingBuffer.GetUnusedSpace());
                }
            }
        }



        if (uTestIndOnFirstFillUp > 0)
        {
            if (uTestWritten < uNUMTESTS)
            {
                if (!xRingBuffer.IsFull())
                {
                    ASURA_UNITTEST_CHECK(false);
                    break;
                }
            }
            else
            {
                if (xRingBuffer.GetCount() != uLastTestFillCount)
                {
                    ASURA_UNITTEST_CHECK(false);
                    break;
                }
            }
        }
        else
        {
            if (xRingBuffer.GetCount() != uLastTestFillCount)
            {
                ASURA_UNITTEST_CHECK(false);
                break;
            }
        }


        while (uTestWritten > uTestRead)
        {
            Asura_Mem::Set(acTempBuffer, 0, sizeof(acTempBuffer));
            const unsigned int uDataLength = auDataLengths[uTestRead];


            for (unsigned int u = 0; u < uDataLength; ++u)
            {
                if (*xRingBuffer.Peek(u) != pcReadOnlyBuffer[u])
                {
                    ASURA_UNITTEST_CHECK(false);
                    break;
                }
            }

            xRingBuffer.Drop(uDataLength);


            if (xRingBuffer.GetReadPos() != auTestOffsets[uTestRead])
            {
                ASURA_UNITTEST_CHECK(false);
                break;
            }
            ++uTestRead;
        }
    }
    while (uTestRead < uNUMTESTS);

}

// match: 0x012E9BB0
void TemplateTreeGeneralTestsTest::PerformTest() {
    Asura_TemplateTree<unsigned int, unsigned int> xTree;
    ASURA_UNITTEST_CHECK_EQUAL(0, xTree.GetNumberOfNodes());

    for (unsigned int uItr = 0; uItr < 10; ++uItr)
    {
        xTree.AddNode(uItr);
    }

    ASURA_UNITTEST_CHECK_EQUAL(10, xTree.GetNumberOfNodes());

    Asura_TemplateTree_ConstIterator<unsigned int, unsigned int> xItr(xTree);
    for (unsigned int uItr = 0; uItr < 10; ++uItr)
    {
        ASURA_UNITTEST_CHECK_EQUAL(uItr, xItr.GetCurrentKey());
        ASURA_UNITTEST_CHECK(!xItr.Done());
        xItr.Next();
    }
    ASURA_UNITTEST_CHECK(xItr.Done());

    xTree.Reset();
    ASURA_UNITTEST_CHECK_EQUAL(0, xTree.GetNumberOfNodes());
}

struct CompFuncType
{
    // match: 0x012EDBA0
    static int Compare(const unsigned int u1, const unsigned int u2) {
        return u1 - u2;
    }
};

// match: 0x012EA180
void TemplateTreeCompFuncGeneralTestsTest::PerformTest()
{
    Asura_TemplateTree<unsigned int, unsigned int, CompFuncType> xTree;
    ASURA_UNITTEST_CHECK_EQUAL(0, xTree.GetNumberOfNodes());

    for (unsigned int uItr = 0; uItr < 10; ++uItr)
    {
        xTree.AddNode(uItr);
    }

    ASURA_UNITTEST_CHECK_EQUAL(10, xTree.GetNumberOfNodes());

    Asura_TemplateTree_ConstIterator<unsigned int, unsigned int, CompFuncType> xItr(xTree);
    for (unsigned int uItr = 0; uItr < 10; ++uItr)
    {
        ASURA_UNITTEST_CHECK_EQUAL(uItr, xItr.GetCurrentKey());
        ASURA_UNITTEST_CHECK(!xItr.Done());
        xItr.Next();
    }
    ASURA_UNITTEST_CHECK(xItr.Done());

    xTree.Reset();
    ASURA_UNITTEST_CHECK_EQUAL(0, xTree.GetNumberOfNodes());
}

// data: 0x01E59D5C
LinkListGeneralTestsTest LinkListGeneralTestsInstance;
// data: 0x01E59D74
Asura_RingBufferGeneralTestsTest Asura_RingBufferGeneralTestsInstance;
// data: 0x01E59D8C
TemplateTreeGeneralTestsTest TemplateTreeGeneralTestsInstance;
// data: 0x01E59DA4
TemplateTreeCompFuncGeneralTestsTest TemplateTreeCompFuncGeneralTestsInstance;
