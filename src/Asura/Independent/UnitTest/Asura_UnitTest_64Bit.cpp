#include "UnitTest/Asura_UnitTest.h"

// data: 0x01E5929C
bool evilg_Asura_UnitTest_64Bit;

// vtable: 0x019A5D94
class SixtyFourBitSizeTestsTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
// match: 0x012395F0
    SixtyFourBitSizeTestsTest() : PARENT("SixtyFourBit: SizeTests") {} protected: virtual void PerformTest(); };
// data: 0x01E592A0
SixtyFourBitSizeTestsTest SixtyFourBitSizeTestsInstance;

// vtable: 0x019A5DBC
class SixtyFourBitOverflowTestsTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
// match: 0x01239740
    SixtyFourBitOverflowTestsTest() : PARENT("SixtyFourBit: OverflowTests") {} protected: virtual void PerformTest(); };
// data: 0x01E592B8
SixtyFourBitOverflowTestsTest SixtyFourBitOverflowTestsInstance;

// vtable: 0x019A5DEC
class SixtyFourBitMin_Max_TestsTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
// match: 0x01239890
    SixtyFourBitMin_Max_TestsTest() : PARENT("SixtyFourBit: Min_Max_Tests") {} protected: virtual void PerformTest(); };
// data: 0x01E592D0
SixtyFourBitMin_Max_TestsTest SixtyFourBitMin_Max_TestsInstance;
// vtable: 0x019A5E1C
class SixtyFourBitClampToRangeTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
// match: 0x012399E0
    SixtyFourBitClampToRangeTest() : PARENT("SixtyFourBit: ClampToRange") {} protected: virtual void PerformTest(); };
// match: 0x01235030
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void SixtyFourBitSizeTestsTest::PerformTest() {
    ASURA_UNITTEST_CHECK_EQUAL(8, sizeof(int64));
    ASURA_UNITTEST_CHECK_EQUAL(8, sizeof(uint64));


    ASURA_UNITTEST_CHECK_EQUAL(8, sizeof(long long));
    ASURA_UNITTEST_CHECK_EQUAL(8, sizeof(unsigned long long));

    ASURA_UNITTEST_CHECK_EQUAL(8, sizeof(0LL));
    ASURA_UNITTEST_CHECK_EQUAL(8, sizeof(0ULL));
}



// match: 0x012354F0
void SixtyFourBitOverflowTestsTest::PerformTest() {
    int64 lZero = 0;
    int64 lOne = 1;
    uint64 ulZero = 0;
    uint64 ulOne = 1;
    uint64 ulMax = 0xFFFFFFFFFFFFFFFFULL;

    ASURA_UNITTEST_CHECK((ulZero - ulOne) == ulMax);
    ASURA_UNITTEST_CHECK(static_cast<int64>(lZero - ulMax) == lOne);
}
// vtable: 0x019A5E48
class SixtyFourBitSortTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
    SixtyFourBitSortTest() : PARENT("SixtyFourBit: Sort") {} protected: virtual void PerformTest(); };
// data: 0x01E592E8
SixtyFourBitClampToRangeTest SixtyFourBitClampToRangeInstance;

// match: 0x01235730
void SixtyFourBitMin_Max_TestsTest::PerformTest() {
    ASURA_UNITTEST_CHECK(0LL == Asura_Maths::Min( 0LL, 1LL ));
    ASURA_UNITTEST_CHECK(0LL == Asura_Maths::Min( 1LL, 0LL ));
    ASURA_UNITTEST_CHECK(0LL == Asura_Maths::Min( 0LL, 0LL ));
    ASURA_UNITTEST_CHECK(1LL == Asura_Maths::Min( 1LL, 1LL ));
    ASURA_UNITTEST_CHECK(1LL == Asura_Maths::Min( 1LL, 2LL ));
    ASURA_UNITTEST_CHECK(1LL == Asura_Maths::Min( 2LL, 1LL ));
    ASURA_UNITTEST_CHECK(998LL == Asura_Maths::Min( 998LL, 999LL ));
    ASURA_UNITTEST_CHECK(-1LL == Asura_Maths::Min( 0LL, -1LL ));
    ASURA_UNITTEST_CHECK(-1LL == Asura_Maths::Min( -1LL, 0LL ));
    ASURA_UNITTEST_CHECK(-2LL == Asura_Maths::Min( -2LL, -1LL ));
    ASURA_UNITTEST_CHECK(-2LL == Asura_Maths::Min( -1LL, -2LL ));
    ASURA_UNITTEST_CHECK(-999LL == Asura_Maths::Min( -998LL, -999LL ));

    ASURA_UNITTEST_CHECK(1LL == Asura_Maths::Max( 0LL, 1LL ));
    ASURA_UNITTEST_CHECK(1LL == Asura_Maths::Max( 1LL, 0LL ));
    ASURA_UNITTEST_CHECK(0LL == Asura_Maths::Max( 0LL, 0LL ));
    ASURA_UNITTEST_CHECK(1LL == Asura_Maths::Max( 1LL, 1LL ));
    ASURA_UNITTEST_CHECK(2LL == Asura_Maths::Max( 1LL, 2LL ));
    ASURA_UNITTEST_CHECK(2LL == Asura_Maths::Max( 2LL, 1LL ));
    ASURA_UNITTEST_CHECK(999LL == Asura_Maths::Max( 998LL, 999LL ));
    ASURA_UNITTEST_CHECK(0LL == Asura_Maths::Max( 0LL, -1LL ));
    ASURA_UNITTEST_CHECK(0LL == Asura_Maths::Max( -1LL, 0LL ));
    ASURA_UNITTEST_CHECK(-1LL == Asura_Maths::Max( -2LL, -1LL ));
    ASURA_UNITTEST_CHECK(-1LL == Asura_Maths::Max( -1LL, -2LL ));
    ASURA_UNITTEST_CHECK(-998LL == Asura_Maths::Max( -998LL, -999LL ));

    ASURA_UNITTEST_CHECK(0ULL == Asura_Maths::Min( 0ULL, 1ULL ));
    ASURA_UNITTEST_CHECK(0ULL == Asura_Maths::Min( 1ULL, 0ULL ));
    ASURA_UNITTEST_CHECK(0ULL == Asura_Maths::Min( 0ULL, 0ULL ));
    ASURA_UNITTEST_CHECK(1ULL == Asura_Maths::Min( 1ULL, 1ULL ));
    ASURA_UNITTEST_CHECK(1ULL == Asura_Maths::Min( 1ULL, 2ULL ));
    ASURA_UNITTEST_CHECK(1ULL == Asura_Maths::Min( 2ULL, 1ULL ));
    ASURA_UNITTEST_CHECK(998ULL == Asura_Maths::Min( 998ULL, 999ULL ));
    ASURA_UNITTEST_CHECK(0ULL == Asura_Maths::Min( 0ULL, (0ULL - 1) ));

    ASURA_UNITTEST_CHECK(1ULL == Asura_Maths::Max( 0ULL, 1ULL ));
    ASURA_UNITTEST_CHECK(1ULL == Asura_Maths::Max( 1ULL, 0ULL ));
    ASURA_UNITTEST_CHECK(0ULL == Asura_Maths::Max( 0ULL, 0ULL ));
    ASURA_UNITTEST_CHECK(1ULL == Asura_Maths::Max( 1ULL, 1ULL ));
    ASURA_UNITTEST_CHECK(2ULL == Asura_Maths::Max( 1ULL, 2ULL ));
    ASURA_UNITTEST_CHECK(2ULL == Asura_Maths::Max( 2ULL, 1ULL ));
    ASURA_UNITTEST_CHECK(999ULL == Asura_Maths::Max( 998ULL, 999ULL ));
    ASURA_UNITTEST_CHECK((0ULL - 1) == Asura_Maths::Max( 0ULL, (0ULL - 1) ));
}


// match: 0x01238100
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void SixtyFourBitClampToRangeTest::PerformTest() {
    ASURA_UNITTEST_CHECK(3 == Asura_Maths::ClampToRange<int64>( 1LL ,3LL ,5LL));
    ASURA_UNITTEST_CHECK(20 == Asura_Maths::ClampToRange<int64>(192LL, 12LL, 20LL));
    ASURA_UNITTEST_CHECK(7 == Asura_Maths::ClampToRange<int64>(7LL, 1LL, 10LL));
    ASURA_UNITTEST_CHECK(3 == Asura_Maths::ClampToRange<uint64>( 1ULL ,3ULL ,5ULL));
    ASURA_UNITTEST_CHECK(20 == Asura_Maths::ClampToRange<uint64>(192ULL, 12ULL, 20ULL));
    ASURA_UNITTEST_CHECK(7 == Asura_Maths::ClampToRange<uint64>(7ULL, 1ULL, 10ULL));
}



// match: 0x01238850
void SixtyFourBitSortTest::PerformTest() {
    int64 lA;
    int64 lB;
    lA = 10;
    lB = -3;
    Asura_Maths::Sort(lA, lB);
    ASURA_UNITTEST_CHECK(lA == -3);
    ASURA_UNITTEST_CHECK(lB == 10);

    lA = 5;
    lB = 5;
    Asura_Maths::Sort(lA, lB);
    ASURA_UNITTEST_CHECK(lA == 5);
    ASURA_UNITTEST_CHECK(lB == 5);

    uint64 ulA;
    uint64 ulB;
    ulA = 10;
    ulB = 3;
    Asura_Maths::Sort(ulA, ulB);
    ASURA_UNITTEST_CHECK(ulA == 3);
    ASURA_UNITTEST_CHECK(ulB == 10);

    ulA = 5;
    ulB = 5;
    Asura_Maths::Sort(ulA, ulB);
    ASURA_UNITTEST_CHECK(ulA == 5);
    ASURA_UNITTEST_CHECK(ulB == 5);
}

// data: 0x01E59300
SixtyFourBitSortTest SixtyFourBitSortInstance;
