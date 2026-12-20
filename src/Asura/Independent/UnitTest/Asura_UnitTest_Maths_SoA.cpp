#include "UnitTest/Asura_UnitTest.h"

// data: 0x01E5B2E0
bool evilg_Asura_UnitTest_Maths_SoA;

// data: 0x01E5B2F0
static Asura_SoA_Float xSoaFloat1234(1.0f, 2.0f, 3.0f, 4.0f);
// data: 0x01E5B300
static Asura_SoA_Float xSoaFloat1234B(1.0f, 2.0f, 3.0f, 4.0f);
// data: 0x01E5B310
static Asura_SoA_Float xSoaFloat0234(0.0f, 2.0f, 3.0f, 4.0f);
// data: 0x01E5B320
static Asura_SoA_Float xSoaFloat1034(1.0f, 0.0f, 3.0f, 4.0f);
// data: 0x01E5B330
static Asura_SoA_Float xSoaFloat1204(1.0f, 2.0f, 0.0f, 4.0f);
// data: 0x01E5B340
static Asura_SoA_Float xSoaFloat1230(1.0f, 2.0f, 3.0f, 0.0f);
// data: 0x01E5B350
static Asura_SoA_Float xSoaFloat0000(0.0f, 0.0f, 0.0f, 0.0f);
// data: 0x01E5B360
static Asura_SoA_Float xSoaFloat1000(1.0f, 0.0f, 0.0f, 0.0f);
// data: 0x01E5B370
static Asura_SoA_Float xSoaFloat0100(0.0f, 1.0f, 0.0f, 0.0f);
// data: 0x01E5B380
static Asura_SoA_Float xSoaFloat0010(0.0f, 0.0f, 1.0f, 0.0f);
// data: 0x01E5B390
static Asura_SoA_Float xSoaFloat0001(0.0f, 0.0f, 0.0f, 1.0f);
// data: 0x01E5B3A0
static Asura_SoA_Float xSoaFloat1111(1.0f, 1.0f, 1.0f, 1.0f);
// data: 0x01E5B3B0
static Asura_SoA_Float xSoaFloat0111(0.0f, 1.0f, 1.0f, 1.0f);
// data: 0x01E5B3C0
static Asura_SoA_Float xSoaFloat1011(1.0f, 0.0f, 1.0f, 1.0f);
// data: 0x01E5B3D0
static Asura_SoA_Float xSoaFloat1101(1.0f, 1.0f, 0.0f, 1.0f);
// data: 0x01E5B3E0
static Asura_SoA_Float xSoaFloat1110(1.0f, 1.0f, 1.0f, 0.0f);
// data: 0x01E5B3F0
static Asura_SoA_Float xSoaFloat2468(2.0f, 4.0f, 6.0f, 8.0f);
// data: 0x01E5B400
static Asura_SoA_Float xSoaFloat2222(2.0f, 2.0f, 2.0f, 2.0f);
// data: 0x01E5B410
static Asura_SoA_Float xSoaFloat3333(3.0f, 3.0f, 3.0f, 3.0f);



// match: 0x01342420
void Asura_SoA_FloatEqualityTest::PerformTest() {
    ASURA_UNITTEST_CHECK(xSoaFloat1234 == xSoaFloat1234);
    ASURA_UNITTEST_CHECK(xSoaFloat1234 == xSoaFloat1234B);
    ASURA_UNITTEST_CHECK(xSoaFloat0000 == xSoaFloat0000);
    ASURA_UNITTEST_CHECK(xSoaFloat1111 == xSoaFloat1111);
    ASURA_UNITTEST_CHECK(!(xSoaFloat0234 == xSoaFloat1234));
    ASURA_UNITTEST_CHECK(!(xSoaFloat1034 == xSoaFloat1234));
    ASURA_UNITTEST_CHECK(!(xSoaFloat1204 == xSoaFloat1234));
    ASURA_UNITTEST_CHECK(!(xSoaFloat1230 == xSoaFloat1234));
    ASURA_UNITTEST_CHECK(!(xSoaFloat0000 == xSoaFloat1234));
    ASURA_UNITTEST_CHECK(!(xSoaFloat0000 == xSoaFloat0234));
    ASURA_UNITTEST_CHECK(!(xSoaFloat0000 == xSoaFloat1034));
    ASURA_UNITTEST_CHECK(!(xSoaFloat0000 == xSoaFloat1204));
    ASURA_UNITTEST_CHECK(!(xSoaFloat0000 == xSoaFloat1230));
    ASURA_UNITTEST_CHECK(!(xSoaFloat0000 == xSoaFloat1111));
}

// match: 0x01342E20
void Asura_SoA_FloatInequalityTest::PerformTest() {
    ASURA_UNITTEST_CHECK(!(xSoaFloat1234 != xSoaFloat1234));
    ASURA_UNITTEST_CHECK(!(xSoaFloat1234 != xSoaFloat1234B));
    ASURA_UNITTEST_CHECK(!(xSoaFloat0000 != xSoaFloat0000));
    ASURA_UNITTEST_CHECK(!(xSoaFloat1111 != xSoaFloat1111));
    ASURA_UNITTEST_CHECK((xSoaFloat0234 != xSoaFloat1234));
    ASURA_UNITTEST_CHECK((xSoaFloat1034 != xSoaFloat1234));
    ASURA_UNITTEST_CHECK((xSoaFloat1204 != xSoaFloat1234));
    ASURA_UNITTEST_CHECK((xSoaFloat1230 != xSoaFloat1234));
    ASURA_UNITTEST_CHECK((xSoaFloat0000 != xSoaFloat1234));
    ASURA_UNITTEST_CHECK((xSoaFloat0000 != xSoaFloat0234));
    ASURA_UNITTEST_CHECK((xSoaFloat0000 != xSoaFloat1034));
    ASURA_UNITTEST_CHECK((xSoaFloat0000 != xSoaFloat1204));
    ASURA_UNITTEST_CHECK((xSoaFloat0000 != xSoaFloat1230));
    ASURA_UNITTEST_CHECK((xSoaFloat0000 != xSoaFloat1111));
}
// match: 0x01343820
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_SoA_FloatConstructorsTest::PerformTest() {
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(0.0f) == xSoaFloat0000);
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(1.0f) == xSoaFloat1111);
}
// match: 0x01343A00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_SoA_FloatMultiplyTest::PerformTest() {
    ASURA_UNITTEST_CHECK(xSoaFloat0000 == (xSoaFloat0000 * xSoaFloat1234));
    ASURA_UNITTEST_CHECK(xSoaFloat1111 == (xSoaFloat1111 * xSoaFloat1111));
    ASURA_UNITTEST_CHECK(xSoaFloat1234 == (xSoaFloat1111 * xSoaFloat1234));
    ASURA_UNITTEST_CHECK(xSoaFloat1234 == (xSoaFloat1234 * xSoaFloat1111));
    ASURA_UNITTEST_CHECK(xSoaFloat0234 == (xSoaFloat1234 * xSoaFloat0111));
    ASURA_UNITTEST_CHECK(xSoaFloat1034 == (xSoaFloat1234 * xSoaFloat1011));
    ASURA_UNITTEST_CHECK(xSoaFloat1204 == (xSoaFloat1234 * xSoaFloat1101));
    ASURA_UNITTEST_CHECK(xSoaFloat1230 == (xSoaFloat1234 * xSoaFloat1110));
}
// match: 0x01344090
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_SoA_FloatAdditionTest::PerformTest() {
    ASURA_UNITTEST_CHECK(xSoaFloat0000 == (xSoaFloat0000 + xSoaFloat0000));
    ASURA_UNITTEST_CHECK(xSoaFloat1111 == (xSoaFloat1111 + xSoaFloat0000));
    ASURA_UNITTEST_CHECK(xSoaFloat1111 == (xSoaFloat0000 + xSoaFloat1111));
    ASURA_UNITTEST_CHECK(xSoaFloat1234 == (xSoaFloat0000 + xSoaFloat1234));
    ASURA_UNITTEST_CHECK(xSoaFloat1234 == (xSoaFloat1234 + xSoaFloat0000));
    ASURA_UNITTEST_CHECK(xSoaFloat2468 == (xSoaFloat1234 + xSoaFloat1234));
}

// data: 0x01E5B420
Asura_SoA_FloatEqualityTest Asura_SoA_FloatEqualityInstance;
// data: 0x01E5B438
Asura_SoA_FloatInequalityTest Asura_SoA_FloatInequalityInstance;
// data: 0x01E5B450
Asura_SoA_FloatConstructorsTest Asura_SoA_FloatConstructorsInstance;
// data: 0x01E5B468
Asura_SoA_FloatMultiplyTest Asura_SoA_FloatMultiplyInstance;
// data: 0x01E5B480
Asura_SoA_FloatAdditionTest Asura_SoA_FloatAdditionInstance;

// data: 0x01E5B4A0
static Asura_SoA_Vector_3 xVec_100_100_100_100(xSoaFloat1111, xSoaFloat0000, xSoaFloat0000);
// data: 0x01E5B4D0
static Asura_SoA_Vector_3 xVec_010_010_010_010(xSoaFloat0000, xSoaFloat1111, xSoaFloat0000);
// data: 0x01E5B500
static Asura_SoA_Vector_3 xVec_001_001_001_001(xSoaFloat0000, xSoaFloat0000, xSoaFloat1111);
// data: 0x01E5B530
static Asura_SoA_Vector_3 xVec_100_010_001_000(xSoaFloat1000, xSoaFloat0100, xSoaFloat0010);
// data: 0x01E5B560
static Asura_SoA_Vector_3 xVec_123_123_123_123(xSoaFloat1111, xSoaFloat2222, xSoaFloat3333);
// data: 0x01E5B590
static Asura_SoA_Vector_3 xVec_111_111_111_111(xSoaFloat1111, xSoaFloat1111, xSoaFloat1111);
// data: 0x01E5B5C0
static Asura_SoA_Vector_3 xVec_111_000_000_000(xSoaFloat1000, xSoaFloat1000, xSoaFloat1000);
// data: 0x01E5B5F0
static Asura_SoA_Vector_3 xVec_000_111_000_000(xSoaFloat0100, xSoaFloat0100, xSoaFloat0100);
// data: 0x01E5B620
static Asura_SoA_Vector_3 xVec_000_000_111_000(xSoaFloat0010, xSoaFloat0010, xSoaFloat0010);
// data: 0x01E5B650
static Asura_SoA_Vector_3 xVec_000_000_000_111(xSoaFloat0001, xSoaFloat0001, xSoaFloat0001);
// match: 0x01344590
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; frame 0x2C8 vs 0x2D8)
void Asura_SoA_Vector_3GetTest::PerformTest() {
    Asura_SoA_Float xSoaFloat1471(1.0f, 4.0f, 7.0f, 1.0f);
    Asura_SoA_Float xSoaFloat2582(2.0f, 5.0f, 8.0f, 2.0f);
    Asura_SoA_Float xSoaFloat3693(3.0f, 6.0f, 9.0f, 3.0f);
    Asura_SoA_Vector_3 xVec_123_456_789_123(xSoaFloat1471, xSoaFloat2582, xSoaFloat3693);

    ASURA_UNITTEST_CHECK(xSoaFloat1471 == xVec_123_456_789_123.GetXXXX());
    ASURA_UNITTEST_CHECK(xSoaFloat2582 == xVec_123_456_789_123.GetYYYY());
    ASURA_UNITTEST_CHECK(xSoaFloat3693 == xVec_123_456_789_123.GetZZZZ());
}

// match: 0x01344990
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_SoA_Vector_3DotProductTest::PerformTest() {
    ASURA_UNITTEST_CHECK(xSoaFloat0000 == xVec_001_001_001_001 * xVec_100_100_100_100);
    ASURA_UNITTEST_CHECK(xSoaFloat0000 == xVec_010_010_010_010 * xVec_100_100_100_100);
    ASURA_UNITTEST_CHECK(xSoaFloat0000 == xVec_100_100_100_100 * xVec_010_010_010_010);
    ASURA_UNITTEST_CHECK(xSoaFloat1111 == xVec_100_100_100_100 * xVec_100_100_100_100);
    ASURA_UNITTEST_CHECK(xSoaFloat1111 == xVec_010_010_010_010 * xVec_010_010_010_010);
    ASURA_UNITTEST_CHECK(xSoaFloat1111 == xVec_001_001_001_001 * xVec_001_001_001_001);

    ASURA_UNITTEST_CHECK(Asura_SoA_Float(14.0f) == xVec_123_123_123_123 * xVec_123_123_123_123);
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(1.0f, 2.0f, 3.0f, 0.0f) == xVec_123_123_123_123 * xVec_100_010_001_000);
}
// match: 0x01345070
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_SoA_Vector_3ApplyMatrixTest::PerformTest() {
    Asura_AMatrix3x3 xMatrix(1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f);
    Asura_SoA_Vector_3 xVec = xVec_111_111_111_111 * xMatrix;
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(6.0f, 6.0f, 6.0f, 6.0f) == xVec.GetXXXX());
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(15.0f, 15.0f, 15.0f, 15.0f) == xVec.GetYYYY());
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(24.0f, 24.0f, 24.0f, 24.0f) == xVec.GetZZZZ());

    xVec = xVec_111_000_000_000 * xMatrix;
    ASURA_UNITTEST_CHECK(Asura_SoA_Float( 6.0f, 0.0f, 0.0f, 0.0f) == xVec.GetXXXX());
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(15.0f, 0.0f, 0.0f, 0.0f) == xVec.GetYYYY());
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(24.0f, 0.0f, 0.0f, 0.0f) == xVec.GetZZZZ());

    xVec = xVec_000_111_000_000 * xMatrix;
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(0.0f, 6.0f, 0.0f, 0.0f) == xVec.GetXXXX());
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(0.0f, 15.0f, 0.0f, 0.0f) == xVec.GetYYYY());
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(0.0f, 24.0f, 0.0f, 0.0f) == xVec.GetZZZZ());

    xVec = xVec_000_000_111_000 * xMatrix;
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(0.0f, 0.0f, 6.0f, 0.0f) == xVec.GetXXXX());
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(0.0f, 0.0f, 15.0f, 0.0f) == xVec.GetYYYY());
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(0.0f, 0.0f, 24.0f, 0.0f) == xVec.GetZZZZ());

    xVec = xVec_000_000_000_111 * xMatrix;
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(0.0f, 0.0f, 0.0f, 6.0f) == xVec.GetXXXX());
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(0.0f, 0.0f, 0.0f, 15.0f) == xVec.GetYYYY());
    ASURA_UNITTEST_CHECK(Asura_SoA_Float(0.0f, 0.0f, 0.0f, 24.0f) == xVec.GetZZZZ());
}

// data: 0x01E5B680
Asura_SoA_Vector_3GetTest Asura_SoA_Vector_3GetInstance;
// data: 0x01E5B698
Asura_SoA_Vector_3DotProductTest Asura_SoA_Vector_3DotProductInstance;
// data: 0x01E5B6B0
Asura_SoA_Vector_3ApplyMatrixTest Asura_SoA_Vector_3ApplyMatrixInstance;
