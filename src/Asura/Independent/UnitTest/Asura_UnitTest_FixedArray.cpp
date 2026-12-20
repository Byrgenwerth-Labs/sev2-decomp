#include "UnitTest/Asura_UnitTest.h"
#include "Collections/Deprecated/Asura_FixedArray.h"

// data: 0x01E598FC
bool evilg_Asura_UnitTest_FixedArray;












// vtable: 0x019A93C0
class FixedArrayGeneralTestsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x012E4520
    FixedArrayGeneralTestsTest() : PARENT("FixedArray: GeneralTests") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E59900
FixedArrayGeneralTestsTest FixedArrayGeneralTestsInstance;
// match: 0x012E1020
// stop: DIFF 7479/7479 (reloc CRC identical): unnamed temp slots ($T) wrap at a different offset after PCH growth (matched 100% at commit 7b6c82f before Asura_PlatformMaths.h additions)
void FixedArrayGeneralTestsTest::PerformTest() {
    Asura_FixedArray<int, 4> xArray;
    xArray[0] = 10;
    xArray[1] = 16;
    xArray[2] = 32;
    xArray[3] = 64;
    ASURA_UNITTEST_CHECK_EQUAL(4, xArray.GetSize());
    ASURA_UNITTEST_CHECK_EQUAL(64, xArray[3]);
    ASURA_UNITTEST_CHECK_EQUAL(32, xArray[2]);
    ASURA_UNITTEST_CHECK_EQUAL(16, xArray[1]);
    ASURA_UNITTEST_CHECK_EQUAL(10, xArray[0]);
    ASURA_UNITTEST_CHECK_EQUAL(64, xArray[3U]);
    ASURA_UNITTEST_CHECK_EQUAL(32, xArray[2U]);
    ASURA_UNITTEST_CHECK_EQUAL(16, xArray[1U]);
    ASURA_UNITTEST_CHECK_EQUAL(10, xArray[0U]);

    const int iTest = xArray[3];
    ASURA_UNITTEST_CHECK_EQUAL(64, iTest);

    Asura_FixedArrayOfBools<4> xBoolArray1;
    ASURA_UNITTEST_CHECK_EQUAL(xBoolArray1.GetSize(), 1);
    ASURA_UNITTEST_CHECK_EQUAL(xBoolArray1.GetNumberOfBools(), 4);
    ASURA_UNITTEST_CHECK_EQUAL(xBoolArray1.GetSize(), sizeof(xBoolArray1));

    Asura_FixedArrayOfBools<8> xBoolArray2;
    ASURA_UNITTEST_CHECK_EQUAL(xBoolArray2.GetSize(), 1);
    ASURA_UNITTEST_CHECK_EQUAL(xBoolArray2.GetNumberOfBools(), 8);
    ASURA_UNITTEST_CHECK_EQUAL(xBoolArray2.GetSize(), sizeof(xBoolArray2));

    Asura_FixedArrayOfBools<100> xBoolArray3;
    ASURA_UNITTEST_CHECK_EQUAL(xBoolArray3.GetSize(), 13);
    ASURA_UNITTEST_CHECK_EQUAL(xBoolArray3.GetNumberOfBools(), 100);
    ASURA_UNITTEST_CHECK_EQUAL(xBoolArray3.GetSize(), sizeof(xBoolArray3));

    Asura_Mem::Set(xBoolArray1, 0, xBoolArray1.GetSize());

    for (unsigned int i = 0; i < xBoolArray1.GetNumberOfBools(); ++i)
    {
        ASURA_UNITTEST_CHECK_EQUAL(static_cast<bool>(xBoolArray1[i] = ((i & 1) == 1)), (i & 1) == 1);
    }
    for (unsigned int i = 0; i < xBoolArray1.GetNumberOfBools(); ++i)
    {
        ASURA_UNITTEST_CHECK_EQUAL(static_cast<bool>(xBoolArray1[i]), (i & 1) == 1);
    }
    for (unsigned int i = 0; i < xBoolArray1.GetNumberOfBools(); ++i)
    {
        ASURA_UNITTEST_CHECK_EQUAL(static_cast<bool>(xBoolArray1[i] ^= ((i & 2) == 2)), ((i & 2) == 2) ^ ((i & 1) == 1));
    }
    for (unsigned int i = 0; i < xBoolArray1.GetNumberOfBools(); ++i)
    {
        ASURA_UNITTEST_CHECK_EQUAL(static_cast<bool>(xBoolArray1[i]), ((i & 2) == 2) ^ ((i & 1) == 1));
    }

    for (unsigned int i = 0; i < xBoolArray1.GetNumberOfBools(); ++i)
    {
        xBoolArray2[i] = static_cast<bool>(xBoolArray1[i] = ((i & 1) == 1));
        ASURA_UNITTEST_CHECK_EQUAL(static_cast<bool>(xBoolArray2[i]), static_cast<bool>(xBoolArray1[i]));
        ASURA_UNITTEST_CHECK_EQUAL(static_cast<bool>(xBoolArray1[i] &= ((i & 2) == 2)), ((i & 1) == 1) & ((i & 2) == 2));
    }

    for (unsigned int i = 0; i < xBoolArray1.GetNumberOfBools(); ++i)
    {
        ASURA_UNITTEST_CHECK_EQUAL(static_cast<bool>(xBoolArray1[i]), ((i & 1) == 1) & ((i & 2) == 2));
    }

    for (unsigned int i = 0; i < xBoolArray1.GetNumberOfBools(); ++i)
    {
        xBoolArray1[i] = static_cast<bool>(xBoolArray2[i]);
        ASURA_UNITTEST_CHECK_EQUAL(static_cast<bool>(xBoolArray1[i] |= ((i & 2) == 2)), ((i & 1) == 1) | ((i & 2) == 2));
    }
    for (unsigned int i = 0; i < xBoolArray1.GetNumberOfBools(); ++i)
    {
        ASURA_UNITTEST_CHECK_EQUAL(static_cast<bool>(xBoolArray1[i]), ((i & 1) == 1) | ((i & 2) == 2));
    }
    for (unsigned int i = 0; i < xBoolArray3.GetNumberOfBools(); ++i)
    {
        xBoolArray3.Set(i, ((i & 1) != 0) ^ ((i & 2) != 0) ^ ((i & 4) != 0) ^ ((i & 8) != 0) ^ ((i & 16) != 0) ^ ((i & 32) != 0) ^ ((i & 64) != 0));
    }
    for (unsigned int i = 0; i < xBoolArray3.GetNumberOfBools(); ++i)
    {
        ASURA_UNITTEST_CHECK_EQUAL(xBoolArray3.Get(i), (((i & 1) != 0) ^ ((i & 2) != 0) ^ ((i & 4) != 0) ^ ((i & 8) != 0) ^ ((i & 16) != 0) ^ ((i & 32) != 0) ^ ((i & 64) != 0)));
    }
}
