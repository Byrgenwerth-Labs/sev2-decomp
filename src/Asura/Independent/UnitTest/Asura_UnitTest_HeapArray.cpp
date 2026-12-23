#include "UnitTest/Asura_UnitTest.h"
#include "Collections/Deprecated/Asura_HeapArray.h"

// data: 0x01E59928
bool evilg_Asura_UnitTest_HeapArray;























// match: 0x012E4670
ASURA_UNITTEST_TEST(HeapArray, GeneralTests) // vtable: 0x019A9454 // data: 0x01E5992C // match: 0x012E56C0
{
    Asura_HeapArray<int> xArray;

    ASURA_UNITTEST_CHECK_EQUAL(0, xArray.Size());
    xArray.SetSize(4);

    xArray[0] = 10;
    xArray[1] = 16;
    xArray[2] = 32;
    xArray[3] = 64;


    ASURA_UNITTEST_CHECK_EQUAL(4, xArray.Size());
    ASURA_UNITTEST_CHECK_EQUAL(64, xArray[3]);
    ASURA_UNITTEST_CHECK_EQUAL(32, xArray[2]);
    ASURA_UNITTEST_CHECK_EQUAL(16, xArray[1]);
    ASURA_UNITTEST_CHECK_EQUAL(10, xArray[0]);


    xArray.Shrink(2);
    ASURA_UNITTEST_CHECK_EQUAL(2, xArray.Size());
    ASURA_UNITTEST_CHECK_EQUAL(16, xArray[1]);
    ASURA_UNITTEST_CHECK_EQUAL(10, xArray[0]);


    xArray.Clear();
    ASURA_UNITTEST_CHECK_EQUAL(0, xArray.Size());
}
