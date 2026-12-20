#include "UnitTest/Asura_UnitTest.h"
// data: 0x01E5B790
bool evilg_Asura_UnitTest_Maths_Trig;
const float fSMALLEPSILON = 0.000001f;
const float fEPSILON = 0.00001f;
const float fEPSILON_3DP = 0.001f;
const float fSinZero = 0.0f;
const float fSin45 = 0.707106f;
const float fSin90 = 1.0f;
const float fSin135 = 0.707106f;
const float fSin180 = 0.0f;
const float fSin225 = -0.707106f;
const float fSin360 = 0.0f;
const float fSinMinus90 = -1.0f;
const float fCosZero = 1.0f;
const float fCos45 = 0.707106f;
const float fCos90 = 0.0f;
const float fCos135 = -0.707106f;
const float fCos180 = -1.0f;
const float fCos225 = -0.707106f;
const float fCos360 = 1.0f;
const float fCosMinus90 = -0.0f;
const float fTanZero = 0.0f;
const float fTan45 = 1.0f;
const float fTanMinus45 = -1.0f;
const float fTan10 = 0.17632698f;
const float fTan20 = 0.36397023f;
// vtable: 0x019B0EB0
class TrigDegToRadTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public: TrigDegToRadTest(); protected: virtual void PerformTest(); };
// vtable: 0x019B0ED0
class TrigRadToDegTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public: TrigRadToDegTest(); protected: virtual void PerformTest(); };
// vtable: 0x019B0EF0
class TrigSineTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public: TrigSineTest(); protected: virtual void PerformTest(); };
// vtable: 0x019B0F0C
class TrigArcSineTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public: TrigArcSineTest(); protected: virtual void PerformTest(); };
// vtable: 0x019B0F28
class TrigCosTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public: TrigCosTest(); protected: virtual void PerformTest(); };
// vtable: 0x019B0F34
class TrigArcCosTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public: TrigArcCosTest(); protected: virtual void PerformTest(); };
// vtable: 0x019B0F40
class TrigTanTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public: TrigTanTest(); protected: virtual void PerformTest(); };
// vtable: 0x019B0F4C
class TrigArcTanTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public: TrigArcTanTest(); protected: virtual void PerformTest(); };
// vtable: 0x019B0F58
class TrigSinCosTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public: TrigSinCosTest(); protected: virtual void PerformTest(); };
// vtable: 0x019B0F64
class TrigSinCos2Test : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public: TrigSinCos2Test(); protected: virtual void PerformTest(); };
// vtable: 0x019B0F70
class TrigSquareRootTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public: TrigSquareRootTest(); protected: virtual void PerformTest(); };
// vtable: 0x019B0F90
class TrigInvSquareRootTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public: TrigInvSquareRootTest(); protected: virtual void PerformTest(); };

// match: 0x01347930
// stop: VC9 $T9999/$T10000 temp sort wrap at current PCH symbol count (identical code & reloc CRC)
void TrigDegToRadTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(Pi, 3.14159274f, fSMALLEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::DegToRad(0.0f), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(Pi / 2.0f, Asura_Maths::DegToRad(90.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Pi, Asura_Maths::DegToRad(180.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Pi * 2.0f, Asura_Maths::DegToRad(360.0f), fEPSILON);
}
// match: 0x01347F20
// stop: VC9 $T9999/$T10000 temp sort wrap at current PCH symbol count (identical code & reloc CRC)
void TrigRadToDegTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::RadToDeg(0.0f), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(90.0f, Asura_Maths::RadToDeg(Pi / 2.0f), fEPSILON);






    ASURA_UNITTEST_CHECK_FLOAT(180.0f, Asura_Maths::RadToDeg(Pi), 2.0f * fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(360.0f, Asura_Maths::RadToDeg(Pi * 2.0f), 4.0f * fEPSILON);
}

// match: 0x01348410
void TrigSineTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(fSinZero, Asura_Maths::Sine(0.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSin45, Asura_Maths::Sine(Asura_Maths::DegToRad(45.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSin90, Asura_Maths::Sine(Asura_Maths::DegToRad(90.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSin135, Asura_Maths::Sine(Asura_Maths::DegToRad(135.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSin180, Asura_Maths::Sine(Asura_Maths::DegToRad(180.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSin225, Asura_Maths::Sine(Asura_Maths::DegToRad(225.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSin360, Asura_Maths::Sine(Asura_Maths::DegToRad(360.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSinMinus90, Asura_Maths::Sine(Asura_Maths::DegToRad(-90.0f)), fEPSILON);


    for (unsigned int u = 0; u < 100; ++u)
    {

        float fRandomFloat = Asura_Random::GetFloat(0.0f, Pi * 2.0f);

        ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sine(fRandomFloat), -1.0f * Asura_Maths::Sine(-1.0f * fRandomFloat), fEPSILON);

        ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Sine(fRandomFloat), Asura_Maths::Cosine(fRandomFloat - (Pi * 0.5f)), fEPSILON);

    }
}

// match: 0x01349100
void TrigArcSineTest::PerformTest() {

    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::ArcSine(fSinZero), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(45.0f), Asura_Maths::ArcSine(fSin45), fEPSILON_3DP);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(90.0f), Asura_Maths::ArcSine(fSin90), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(45.0f), Asura_Maths::ArcSine(fSin135), fEPSILON_3DP);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(0.0f), Asura_Maths::ArcSine(fSin180), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(-45.0f), Asura_Maths::ArcSine(fSin225), fEPSILON_3DP);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(0.0f), Asura_Maths::ArcSine(fSin360), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(-90.0f), Asura_Maths::ArcSine(fSinMinus90), fEPSILON);
}

// match: 0x01349AC0
void TrigCosTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(fCosZero, Asura_Maths::Cosine(0.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos45, Asura_Maths::Cosine(Asura_Maths::DegToRad(45.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos90, Asura_Maths::Cosine(Asura_Maths::DegToRad(90.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos135, Asura_Maths::Cosine(Asura_Maths::DegToRad(135.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos180, Asura_Maths::Cosine(Asura_Maths::DegToRad(180.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos225, Asura_Maths::Cosine(Asura_Maths::DegToRad(225.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos360, Asura_Maths::Cosine(Asura_Maths::DegToRad(360.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCosMinus90, Asura_Maths::Cosine(Asura_Maths::DegToRad(-90.0f)), fEPSILON);


    for (unsigned int u = 0; u < 100; ++u)
    {
        float fRandomFloat = Asura_Random::GetFloat(0.0f, Pi * 2.0f);

        ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Cosine(fRandomFloat), Asura_Maths::Cosine(-1.0f * fRandomFloat), fEPSILON);

        ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Cosine(fRandomFloat), Asura_Maths::Sine((Pi * 0.5f) + fRandomFloat), fEPSILON);
    }
}

// match: 0x0134A7A0
void TrigArcCosTest::PerformTest() {

    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::ArcCosine(fCosZero), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(45.0f), Asura_Maths::ArcCosine(fCos45), fEPSILON_3DP);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(90.0f), Asura_Maths::ArcCosine(fCos90), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(135.0f), Asura_Maths::ArcCosine(fCos135), fEPSILON_3DP);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(180.0f), Asura_Maths::ArcCosine(fCos180), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(135.0f), Asura_Maths::ArcCosine(fCos225), fEPSILON_3DP);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(0.0f), Asura_Maths::ArcCosine(fCos360), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(90.0f), Asura_Maths::ArcCosine(fCosMinus90), fEPSILON);
}

// match: 0x0134B170
void TrigTanTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(fTanZero, Asura_Maths::Tangent(Asura_Maths::DegToRad(0.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fTan45, Asura_Maths::Tangent(Asura_Maths::DegToRad(45.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fTanMinus45, Asura_Maths::Tangent(Asura_Maths::DegToRad(-45.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fTan10, Asura_Maths::Tangent(Asura_Maths::DegToRad(10.0f)), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fTan20, Asura_Maths::Tangent(Asura_Maths::DegToRad(20.0f)), fEPSILON);


    for (unsigned int u = 0; u < 100; ++u)
    {
        float fRandomFloat = Asura_Random::GetFloat(0.0f, Pi * 2.0f);

        ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::Tangent(fRandomFloat), -1.0f * Asura_Maths::Tangent(-1.0f * fRandomFloat), fEPSILON);
    }
}

// match: 0x0134B950
void TrigArcTanTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(0.0f), Asura_Maths::ArcTangent(fTanZero, 1.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(45.0f), Asura_Maths::ArcTangent(fTan45, 1.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(-45.0f), Asura_Maths::ArcTangent(fTanMinus45, 1.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(10.0f), Asura_Maths::ArcTangent(fTan10, 1.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(20.0f), Asura_Maths::ArcTangent(fTan20, 1.0f), fEPSILON);
}

// match: 0x0134BF90
void TrigSinCosTest::PerformTest() {
    float fSin;
    float fCos;
    Asura_Maths::SinCos(0.0f, fSin, fCos);
    ASURA_UNITTEST_CHECK_FLOAT(fSinZero, fSin, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCosZero, fCos, fEPSILON);

    Asura_Maths::SinCos(Asura_Maths::DegToRad(45.0f), fSin, fCos);
    ASURA_UNITTEST_CHECK_FLOAT(fSin45, fSin, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos45, fCos, fEPSILON);

    Asura_Maths::SinCos(Asura_Maths::DegToRad(90.0f), fSin, fCos);
    ASURA_UNITTEST_CHECK_FLOAT(fSin90, fSin, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos90, fCos, fEPSILON);

    Asura_Maths::SinCos(Asura_Maths::DegToRad(135.0f), fSin, fCos);
    ASURA_UNITTEST_CHECK_FLOAT(fSin135, fSin, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos135, fCos, fEPSILON);

    Asura_Maths::SinCos(Asura_Maths::DegToRad(180.0f), fSin, fCos);
    ASURA_UNITTEST_CHECK_FLOAT(fSin180, fSin, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos180, fCos, fEPSILON);

    Asura_Maths::SinCos(Asura_Maths::DegToRad(225.0f), fSin, fCos);
    ASURA_UNITTEST_CHECK_FLOAT(fSin225, fSin, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos225, fCos, fEPSILON);

    Asura_Maths::SinCos(Asura_Maths::DegToRad(360.0f), fSin, fCos);
    ASURA_UNITTEST_CHECK_FLOAT(fSin360, fSin, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos360, fCos, fEPSILON);

    Asura_Maths::SinCos(Asura_Maths::DegToRad(-90.0f), fSin, fCos);
    ASURA_UNITTEST_CHECK_FLOAT(fSinMinus90, fSin, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCosMinus90, fCos, fEPSILON);
}

// match: 0x0134D390
// stop: VC9 $T9999/$T10000 temp sort wrap at current PCH symbol count (identical code & reloc CRC)
void TrigSinCos2Test::PerformTest() {
    float fSin0, fCos0;
    float fSin1, fCos1;

    Asura_Maths::SinCos2(0.0f, Asura_Maths::DegToRad(45.0f), fSin0, fCos0, fSin1, fCos1);
    ASURA_UNITTEST_CHECK_FLOAT(fSinZero, fSin0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCosZero, fCos0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSin45, fSin1, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos45, fCos1, fEPSILON);

    Asura_Maths::SinCos2(Asura_Maths::DegToRad(45.0f), 0.0f, fSin1, fCos1, fSin0, fCos0);
    ASURA_UNITTEST_CHECK_FLOAT(fSinZero, fSin0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCosZero, fCos0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSin45, fSin1, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos45, fCos1, fEPSILON);

    Asura_Maths::SinCos2(Asura_Maths::DegToRad(90.0f), Asura_Maths::DegToRad(135.0f), fSin0, fCos0, fSin1, fCos1);
    ASURA_UNITTEST_CHECK_FLOAT(fSin90, fSin0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos90, fCos0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSin135, fSin1, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos135, fCos1, fEPSILON);

    Asura_Maths::SinCos2(Asura_Maths::DegToRad(135.0f), Asura_Maths::DegToRad(90.0f), fSin1, fCos1, fSin0, fCos0);
    ASURA_UNITTEST_CHECK_FLOAT(fSin90, fSin0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos90, fCos0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSin135, fSin1, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos135, fCos1, fEPSILON);

    Asura_Maths::SinCos2(Asura_Maths::DegToRad(180.0f), Asura_Maths::DegToRad(225.0f), fSin0, fCos0, fSin1, fCos1);
    ASURA_UNITTEST_CHECK_FLOAT(fSin180, fSin0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos180, fCos0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSin225, fSin1, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos225, fCos1, fEPSILON);

    Asura_Maths::SinCos2(Asura_Maths::DegToRad(225.0f), Asura_Maths::DegToRad(180.0f), fSin1, fCos1, fSin0, fCos0);
    ASURA_UNITTEST_CHECK_FLOAT(fSin180, fSin0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos180, fCos0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSin225, fSin1, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos225, fCos1, fEPSILON);

    Asura_Maths::SinCos2(Asura_Maths::DegToRad(360.0f), Asura_Maths::DegToRad(-90.0f), fSin0, fCos0, fSin1, fCos1);
    ASURA_UNITTEST_CHECK_FLOAT(fSin360, fSin0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos360, fCos0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSinMinus90, fSin1, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCosMinus90, fCos1, fEPSILON);

    Asura_Maths::SinCos2(Asura_Maths::DegToRad(-90.0f), Asura_Maths::DegToRad(360.0f), fSin1, fCos1, fSin0, fCos0);
    ASURA_UNITTEST_CHECK_FLOAT(fSin360, fSin0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCos360, fCos0, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fSinMinus90, fSin1, fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(fCosMinus90, fCos1, fEPSILON);
}

// match: 0x0134FF10
void TrigSquareRootTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::Sqrt(0.0f), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Maths::Sqrt(1.0f), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(2.0f, Asura_Maths::Sqrt(4.0f), fSMALLEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(3.0f, Asura_Maths::Sqrt(9.0f), fSMALLEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(154.365f, Asura_Maths::Sqrt(23828.5547f), fEPSILON);

    for (unsigned int u = 0; u < 100; ++u)
    {
        float fRandomFloat = Asura_Random::GetFloat(0.0f, 999.9f);
        ASURA_UNITTEST_CHECK_FLOAT(fRandomFloat, Asura_Maths::Sqrt(fRandomFloat * fRandomFloat), fEPSILON_3DP);
    }
}

// match: 0x01350730
void TrigInvSquareRootTest::PerformTest() {
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Maths::InvSqrt(1.0f), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.5f, Asura_Maths::InvSqrt(4.0f), fSMALLEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f / 3.0f, Asura_Maths::InvSqrt(9.0f), fEPSILON);

    for (unsigned int u = 0; u < 100; ++u)
    {
        float fRandomFloat = Asura_Random::GetFloat(0.1f, 999.9f);
        ASURA_UNITTEST_CHECK_FLOAT(1.0f / Asura_Maths::Sqrt(fRandomFloat), Asura_Maths::InvSqrt(fRandomFloat), fEPSILON_3DP);
    }
}

// match: 0x01350CF0
TrigDegToRadTest::TrigDegToRadTest() : PARENT("Trig: DegToRad") {}
// data: 0x01E5B794
TrigDegToRadTest TrigDegToRadInstance;

// match: 0x01350E40
TrigRadToDegTest::TrigRadToDegTest() : PARENT("Trig: RadToDeg") {}
// data: 0x01E5B7B0
TrigRadToDegTest TrigRadToDegInstance;

// match: 0x01350F90
TrigSineTest::TrigSineTest() : PARENT("Trig: Sine") {}
// data: 0x01E5B7CC
TrigSineTest TrigSineInstance;

// match: 0x013510E0
TrigArcSineTest::TrigArcSineTest() : PARENT("Trig: ArcSine") {}
// data: 0x01E5B7E4
TrigArcSineTest TrigArcSineInstance;

// match: 0x01351230
TrigCosTest::TrigCosTest() : PARENT("Trig: Cos") {}
// data: 0x01E5B7FC
TrigCosTest TrigCosInstance;

// match: 0x01351380
TrigArcCosTest::TrigArcCosTest() : PARENT("Trig: ArcCos") {}
// data: 0x01E5B814
TrigArcCosTest TrigArcCosInstance;

// match: 0x013514D0
TrigTanTest::TrigTanTest() : PARENT("Trig: Tan") {}
// data: 0x01E5B82C
TrigTanTest TrigTanInstance;

// match: 0x01351620
TrigArcTanTest::TrigArcTanTest() : PARENT("Trig: ArcTan") {}
// data: 0x01E5B844
TrigArcTanTest TrigArcTanInstance;

// match: 0x01351770
TrigSinCosTest::TrigSinCosTest() : PARENT("Trig: SinCos") {}
// data: 0x01E5B85C
TrigSinCosTest TrigSinCosInstance;

// match: 0x013518C0
TrigSinCos2Test::TrigSinCos2Test() : PARENT("Trig: SinCos2") {}
// data: 0x01E5B874
TrigSinCos2Test TrigSinCos2Instance;

// match: 0x01351A10
TrigSquareRootTest::TrigSquareRootTest() : PARENT("Trig: SquareRoot") {}
// data: 0x01E5B88C
TrigSquareRootTest TrigSquareRootInstance;

// match: 0x01351B60
TrigInvSquareRootTest::TrigInvSquareRootTest() : PARENT("Trig: InvSquareRoot") {}
// data: 0x01E5B8A4
TrigInvSquareRootTest TrigInvSquareRootInstance;
