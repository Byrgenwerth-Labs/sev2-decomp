#include "UnitTest/Asura_UnitTest.h"
// data: 0x01E5B790
bool evilg_Asura_UnitTest_Maths_Trig;
// data: 0x019B0DB8
const float fSMALLEPSILON = 0.000001f;
const float fEPSILON = 0.00001f;
// data: 0x019B0DC0
const float fEPSILON_3DP = 0.001f;
// data: 0x019B0DC4
const float fSinZero = 0.0f;
// data: 0x019B0DC8
const float fSin45 = 0.707106f;
// data: 0x019B0DCC
const float fSin90 = 1.0f;
// data: 0x019B0DD0
const float fSin135 = 0.707106f;
// data: 0x019B0DD4
const float fSin180 = 0.0f;
// data: 0x019B0DD8
const float fSin225 = -0.707106f;
// data: 0x019B0DDC
const float fSin360 = 0.0f;
// data: 0x019B0DE0
const float fSinMinus90 = -1.0f;
// data: 0x019B0DE4
const float fCosZero = 1.0f;
// data: 0x019B0DE8
const float fCos45 = 0.707106f;
// data: 0x019B0DEC
const float fCos90 = 0.0f;
// data: 0x019B0DF0
const float fCos135 = -0.707106f;
// data: 0x019B0DF4
const float fCos180 = -1.0f;
// data: 0x019B0DF8
const float fCos225 = -0.707106f;
// data: 0x019B0DFC
const float fCos360 = 1.0f;
// data: 0x019B0E00
const float fCosMinus90 = -0.0f;
// data: 0x019B0E04
const float fTanZero = 0.0f;
// data: 0x019B0E08
const float fTan45 = 1.0f;
// data: 0x019B0E0C
const float fTanMinus45 = -1.0f;
// data: 0x019B0E10
const float fTan10 = 0.17632698f;
// data: 0x019B0E14
const float fTan20 = 0.36397023f;


// match: 0x01347930
ASURA_UNITTEST_TEST(Trig, DegToRad) // vtable: 0x019B0EB0 // data: 0x01E5B794 // match: 0x01350CF0
{
    ASURA_UNITTEST_CHECK_FLOAT(Pi, 3.14159274f, fSMALLEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::DegToRad(0.0f), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(Pi / 2.0f, Asura_Maths::DegToRad(90.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Pi, Asura_Maths::DegToRad(180.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Pi * 2.0f, Asura_Maths::DegToRad(360.0f), fEPSILON);
}
// match: 0x01347F20
ASURA_UNITTEST_TEST(Trig, RadToDeg) // vtable: 0x019B0ED0 // data: 0x01E5B7B0 // match: 0x01350E40
{
    ASURA_UNITTEST_CHECK_FLOAT(0.0f, Asura_Maths::RadToDeg(0.0f), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(90.0f, Asura_Maths::RadToDeg(Pi / 2.0f), fEPSILON);






    ASURA_UNITTEST_CHECK_FLOAT(180.0f, Asura_Maths::RadToDeg(Pi), 2.0f * fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(360.0f, Asura_Maths::RadToDeg(Pi * 2.0f), 4.0f * fEPSILON);
}
// match: 0x01348410
ASURA_UNITTEST_TEST(Trig, Sine) // vtable: 0x019B0EF0 // data: 0x01E5B7CC // match: 0x01350F90
{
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
ASURA_UNITTEST_TEST(Trig, ArcSine) // vtable: 0x019B0F0C // data: 0x01E5B7E4 // match: 0x013510E0
{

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
ASURA_UNITTEST_TEST(Trig, Cos) // vtable: 0x019B0F28 // data: 0x01E5B7FC // match: 0x01351230
{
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
ASURA_UNITTEST_TEST(Trig, ArcCos) // vtable: 0x019B0F34 // data: 0x01E5B814 // match: 0x01351380
{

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
ASURA_UNITTEST_TEST(Trig, Tan) // vtable: 0x019B0F40 // data: 0x01E5B82C // match: 0x013514D0
{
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
ASURA_UNITTEST_TEST(Trig, ArcTan) // vtable: 0x019B0F4C // data: 0x01E5B844 // match: 0x01351620
{
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(0.0f), Asura_Maths::ArcTangent(fTanZero, 1.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(45.0f), Asura_Maths::ArcTangent(fTan45, 1.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(-45.0f), Asura_Maths::ArcTangent(fTanMinus45, 1.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(10.0f), Asura_Maths::ArcTangent(fTan10, 1.0f), fEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(Asura_Maths::DegToRad(20.0f), Asura_Maths::ArcTangent(fTan20, 1.0f), fEPSILON);
}
// match: 0x0134BF90
ASURA_UNITTEST_TEST(Trig, SinCos) // vtable: 0x019B0F58 // data: 0x01E5B85C // match: 0x01351770
{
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
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
ASURA_UNITTEST_TEST(Trig, SinCos2) // vtable: 0x019B0F64 // data: 0x01E5B874 // match: 0x013518C0
{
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
ASURA_UNITTEST_TEST(Trig, SquareRoot) // vtable: 0x019B0F70 // data: 0x01E5B88C // match: 0x01351A10
{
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
ASURA_UNITTEST_TEST(Trig, InvSquareRoot) // vtable: 0x019B0F90 // data: 0x01E5B8A4 // match: 0x01351B60
{
    ASURA_UNITTEST_CHECK_FLOAT(1.0f, Asura_Maths::InvSqrt(1.0f), 0.0f);
    ASURA_UNITTEST_CHECK_FLOAT(0.5f, Asura_Maths::InvSqrt(4.0f), fSMALLEPSILON);
    ASURA_UNITTEST_CHECK_FLOAT(1.0f / 3.0f, Asura_Maths::InvSqrt(9.0f), fEPSILON);

    for (unsigned int u = 0; u < 100; ++u)
    {
        float fRandomFloat = Asura_Random::GetFloat(0.1f, 999.9f);
        ASURA_UNITTEST_CHECK_FLOAT(1.0f / Asura_Maths::Sqrt(fRandomFloat), Asura_Maths::InvSqrt(fRandomFloat), fEPSILON_3DP);
    }
}
