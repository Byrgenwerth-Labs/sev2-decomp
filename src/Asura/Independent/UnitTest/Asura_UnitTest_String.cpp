#include "UnitTest/Asura_UnitTest.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/Asura_Maths.h"

// data: 0x01E5CA48
bool evilg_Asura_UnitTest_String;
// data: 0x01E5CA49
bool evilg_bStringUnitTestExpectsFail;

// vtable: 0x019B85DC
class Asura_StringUtilGeneralTestsTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
    // match: 0x013A3120
    Asura_StringUtilGeneralTestsTest() : PARENT("Asura_StringUtil: GeneralTests") {}
protected: virtual void PerformTest(); };

// vtable: 0x019B8610
class StringGeneralTestsTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
    // match: 0x013A3270
    StringGeneralTestsTest() : PARENT("String: GeneralTests") {}
protected: virtual void PerformTest(); };

// vtable: 0x019B8638
class StringBufferGeneralTestsTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
    // match: 0x013A33C0
    StringBufferGeneralTestsTest() : PARENT("StringBuffer: GeneralTests") {}
protected: virtual void PerformTest(); };

// data: 0x01E5CA4C
Asura_StringUtilGeneralTestsTest Asura_StringUtilGeneralTestsInstance;

// match: 0x013953E0
void Asura_StringUtilGeneralTestsTest::PerformTest()
{
    int iTest = Asura_StringUtil::CountInstancesOfString("*****test**hello***f", "***");
    ASURA_UNITTEST_CHECK(( iTest == 2 ));
    iTest = Asura_StringUtil::CountInstancesOfString("test-|-moretest-|-|-|-", "-|-");
    ASURA_UNITTEST_CHECK(( iTest == 3 ));
    iTest = Asura_StringUtil::CountInstancesOfString("testBbtestbBBbbbB", "b");
    ASURA_UNITTEST_CHECK(( iTest == 5 ));

    unsigned int uTestStart = 0;
    unsigned int uTestLen = 0;
    bool bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", "*", 1, 0, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 0 && uTestLen == 4 ));
    bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", "*", 1, 1, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 5 && uTestLen == 5 ));
    bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", "*", 1, 2, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 11 && uTestLen == 5 ));
    bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", "*", 1, 3, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( !bFound ));

    bFound = Asura_StringUtil::FindStringPartByIndex("test", "*", 1, 0, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 0 && uTestLen == 4));

    bFound = Asura_StringUtil::FindStringPartByIndex("test", "*", 1, 1, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( !bFound ));


    bFound = Asura_StringUtil::FindStringPartByIndex("test", "12345", 5, 0, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 0 && uTestLen == 4));
    bFound = Asura_StringUtil::FindStringPartByIndex("test", "12345", 5, 1, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( !bFound));


    bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", '*', 0, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 0 && uTestLen == 4 ));
    bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", '*', 1, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 5 && uTestLen == 5 ));
    bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", '*', 2, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 11 && uTestLen == 5 ));
    bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", '*', 3, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( !bFound ));

    bFound = Asura_StringUtil::FindStringPartByIndex("test", '*', 0, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 0 && uTestLen == 4));

    bFound = Asura_StringUtil::FindStringPartByIndex("test", '*', 1, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( !bFound ));


    bFound = Asura_StringUtil::FindStringPartByIndex(L"test*test2*test3", L'*', 0, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 0 && uTestLen == 4 ));
    bFound = Asura_StringUtil::FindStringPartByIndex(L"test*test2*test3", L'*', 1, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 5 && uTestLen == 5 ));
    bFound = Asura_StringUtil::FindStringPartByIndex(L"test*test2*test3", L'*', 2, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 11 && uTestLen == 5 ));
    bFound = Asura_StringUtil::FindStringPartByIndex(L"test*test2*test3", L'*', 3, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( !bFound ));

    bFound = Asura_StringUtil::FindStringPartByIndex(L"test", L'*', 0, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 0 && uTestLen == 4));

    bFound = Asura_StringUtil::FindStringPartByIndex(L"test", L'*', 1, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( !bFound ));

    bFound = Asura_StringUtil::FindStringPartByIndex("ThisIsATestAndItIsAwesome", "Is", 2, 0, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 0 && uTestLen == 4 ));
    bFound = Asura_StringUtil::FindStringPartByIndex("ThisIsATestAndItIsAwesome", "Is", 2, 1, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 6 && uTestLen == 10 ));
    bFound = Asura_StringUtil::FindStringPartByIndex("ThisIsATestAndItIsAwesome", "Is", 2, 2, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 18 && uTestLen == 7 ));
    bFound = Asura_StringUtil::FindStringPartByIndex("ThisIsATestAndItIsAwesome", "Is", 2, 3, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( !bFound ));

    bFound = Asura_StringUtil::FindStringPartByIndex("Test", "Test", 4, 0, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 0 && uTestLen == 0 ));
    bFound = Asura_StringUtil::FindStringPartByIndex("Test", "Test", 4, 1, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( bFound && uTestStart == 4 && uTestLen == 0 ));
    bFound = Asura_StringUtil::FindStringPartByIndex("Test", "Test", 4, 2, uTestStart, uTestLen);
    ASURA_UNITTEST_CHECK(( !bFound ));

    {
        char acBuffer[6];
        const char *szHello = "hello";
        const char *szHelloCaps = "Hello";
        const char *szGoodbye = "goodbye";
        const char *szYay = "Yay!";
        unsigned int uCharsWritten = Asura_StringUtil::Copy(acBuffer, szHello, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare(szHello, acBuffer, false));
        ASURA_UNITTEST_CHECK(uCharsWritten == 5);
        uCharsWritten = Asura_StringUtil::Copy(acBuffer, szGoodbye, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare("goodb", acBuffer, false));
        ASURA_UNITTEST_CHECK(uCharsWritten == 5);
        uCharsWritten = Asura_StringUtil::Copy(acBuffer, szYay, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare(szYay, acBuffer, false));
        ASURA_UNITTEST_CHECK(uCharsWritten == 4);


        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare(szHello, szHelloCaps, true));

        ASURA_UNITTEST_CHECK(Asura_StringUtil::Compare(szGoodbye, szHello, false) < 0);
        ASURA_UNITTEST_CHECK(Asura_StringUtil::Compare(szHello, szGoodbye, false) > 0);

        ASURA_UNITTEST_CHECK(Asura_StringUtil::Compare(szHelloCaps, szHello, false) < 0);
        ASURA_UNITTEST_CHECK(Asura_StringUtil::Compare(szHello, szHelloCaps, false) > 0);
        ASURA_UNITTEST_CHECK(Asura_StringUtil::Compare(szGoodbye, szHelloCaps, false) > 0);
        ASURA_UNITTEST_CHECK(Asura_StringUtil::Compare(szGoodbye, szHelloCaps, true) < 0);
    }

    {
        wchar_t awcBuffer[6];
        const wchar_t *wszHello = L"hello";
        const wchar_t *wszHelloCaps = L"Hello";
        const wchar_t *wszGoodbye = L"goodbye";
        const wchar_t *wszYay = L"Yay!";
        unsigned int uCharsWritten = Asura_StringUtil::Copy(awcBuffer, wszHello, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare(wszHello, awcBuffer, false));
        ASURA_UNITTEST_CHECK(uCharsWritten == 5);
        uCharsWritten = Asura_StringUtil::Copy(awcBuffer, wszGoodbye, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare(L"goodb", awcBuffer, false));
        ASURA_UNITTEST_CHECK(uCharsWritten == 5);
        uCharsWritten = Asura_StringUtil::Copy(awcBuffer, wszYay, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare(wszYay, awcBuffer, false));
        ASURA_UNITTEST_CHECK(uCharsWritten == 4);


        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare(wszHello, wszHelloCaps, true));

        ASURA_UNITTEST_CHECK(Asura_StringUtil::Compare(wszGoodbye, wszHello, false) < 0);
        ASURA_UNITTEST_CHECK(Asura_StringUtil::Compare(wszHello, wszGoodbye, false) > 0);

        ASURA_UNITTEST_CHECK(Asura_StringUtil::Compare(wszHelloCaps, wszHello, false) < 0);
        ASURA_UNITTEST_CHECK(Asura_StringUtil::Compare(wszHello, wszHelloCaps, false) > 0);
        ASURA_UNITTEST_CHECK(Asura_StringUtil::Compare(wszGoodbye, wszHelloCaps, false) > 0);
        ASURA_UNITTEST_CHECK(Asura_StringUtil::Compare(wszGoodbye, wszHelloCaps, true) < 0);
    }

    {
        char acBuffer[6];
        const char *szHello = "hi";
        const char *szGoodbye = "bye";
        unsigned int uNewLength;

        Asura_StringUtil::Copy(acBuffer, szHello, 6);
        uNewLength = Asura_StringUtil::Concatenate(acBuffer, szHello, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare("hihi", acBuffer, false));
        ASURA_UNITTEST_CHECK(uNewLength == 4);

        Asura_StringUtil::Copy(acBuffer, szHello, 6);
        uNewLength = Asura_StringUtil::Concatenate(acBuffer, szGoodbye, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare("hibye", acBuffer, false));
        ASURA_UNITTEST_CHECK(uNewLength == 5);
        uNewLength = Asura_StringUtil::Concatenate(acBuffer, szGoodbye, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare("hibye", acBuffer, false));
        ASURA_UNITTEST_CHECK(uNewLength == 5);

        Asura_StringUtil::Copy(acBuffer, szGoodbye, 6);
        uNewLength = Asura_StringUtil::Concatenate(acBuffer, szGoodbye, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare("byeby", acBuffer, false));
        ASURA_UNITTEST_CHECK(uNewLength == 5);
    }

    {
        wchar_t awcBuffer[6];
        const wchar_t *wszHello = L"hi";
        const wchar_t *wszGoodbye = L"bye";
        unsigned int uNewLength;

        Asura_StringUtil::Copy(awcBuffer, wszHello, 6);
        uNewLength = Asura_StringUtil::Concatenate(awcBuffer, wszHello, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare(L"hihi", awcBuffer, false));
        ASURA_UNITTEST_CHECK(uNewLength == 4);

        Asura_StringUtil::Copy(awcBuffer, wszHello, 6);
        uNewLength = Asura_StringUtil::Concatenate(awcBuffer, wszGoodbye, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare(L"hibye", awcBuffer, false));
        ASURA_UNITTEST_CHECK(uNewLength == 5);
        uNewLength = Asura_StringUtil::Concatenate(awcBuffer, wszGoodbye, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare(L"hibye", awcBuffer, false));
        ASURA_UNITTEST_CHECK(uNewLength == 5);

        Asura_StringUtil::Copy(awcBuffer, wszGoodbye, 6);
        uNewLength = Asura_StringUtil::Concatenate(awcBuffer, wszGoodbye, 6);
        ASURA_UNITTEST_CHECK(!Asura_StringUtil::Compare(L"byeby", awcBuffer, false));
        ASURA_UNITTEST_CHECK(uNewLength == 5);
    }



    {

        const unsigned int uTestBufferLength = 11;



        evilg_bStringUnitTestExpectsFail = true;

        {
            signed char cTestHex = 0;
            ASURA_UNITTEST_CHECK(Asura_StringUtil::GetIntegralValue< signed char >( "-0x0", &cTestHex, false ) == false);
            ASURA_UNITTEST_CHECK_EQUAL(cTestHex, 0);
        }

        {
            signed char cTest = 0;
            char acTestBuffer[uTestBufferLength];
            Asura_PrintfToBfr(acTestBuffer, "%d", uTestBufferLength, true, -129);
            ASURA_UNITTEST_CHECK(Asura_StringUtil::GetIntegralValue< signed char >( acTestBuffer, &cTest, false ) == false);
            ASURA_UNITTEST_CHECK_EQUAL(cTest, 0);
        }

        {
            signed char cTest = 0;
            char acTestBuffer[uTestBufferLength];
            Asura_PrintfToBfr(acTestBuffer, "%d", uTestBufferLength, true, 128);
            ASURA_UNITTEST_CHECK(Asura_StringUtil::GetIntegralValue< signed char >( acTestBuffer, &cTest, false ) == false);
            ASURA_UNITTEST_CHECK_EQUAL(cTest, 0);
        }
        evilg_bStringUnitTestExpectsFail = false;

        {
            signed char cTest = 0, cTestHex = 0;
            char acTestBuffer[uTestBufferLength], acTestBufferHex[uTestBufferLength];
            Asura_PrintfToBfr(acTestBuffer, "%d", uTestBufferLength, true, -128);
            Asura_PrintfToBfr(acTestBufferHex, "0x%08x", uTestBufferLength, true, -128);
            ASURA_UNITTEST_CHECK(Asura_StringUtil::GetIntegralValue< signed char >( acTestBuffer, &cTest, false ));
            ASURA_UNITTEST_CHECK(Asura_StringUtil::GetIntegralValue< signed char >( acTestBufferHex, &cTestHex, false ));
            ASURA_UNITTEST_CHECK_EQUAL(cTest, -128);
            ASURA_UNITTEST_CHECK_EQUAL(cTestHex, -128);
        }


        {
            signed char cTest = 0, cTestHex = 0;
            char acTestBuffer[uTestBufferLength], acTestBufferHex[uTestBufferLength];
            Asura_PrintfToBfr(acTestBuffer, "%d", uTestBufferLength, true, 127);
            Asura_PrintfToBfr(acTestBufferHex, "0x%08x", uTestBufferLength, true, 127);
            ASURA_UNITTEST_CHECK(Asura_StringUtil::GetIntegralValue< signed char >( acTestBuffer, &cTest, false ));
            ASURA_UNITTEST_CHECK(Asura_StringUtil::GetIntegralValue< signed char >( acTestBufferHex, &cTestHex, false ));
            ASURA_UNITTEST_CHECK_EQUAL(cTest, 127);
            ASURA_UNITTEST_CHECK_EQUAL(cTestHex, 127);
        }




        evilg_bStringUnitTestExpectsFail = true;

        {
            unsigned char ucTest = 0;
            ASURA_UNITTEST_CHECK(Asura_StringUtil::GetIntegralValue< unsigned char >( "-1", &ucTest, false ) == false);
            ASURA_UNITTEST_CHECK_EQUAL(ucTest, 1);
        }

        {
            unsigned char ucTest = 0;
            char acTestBuffer[uTestBufferLength];
            Asura_PrintfToBfr(acTestBuffer, "%d", uTestBufferLength, true, -256);
            ASURA_UNITTEST_CHECK(Asura_StringUtil::GetIntegralValue< unsigned char >( acTestBuffer, &ucTest, false ) == false);
            ASURA_UNITTEST_CHECK_EQUAL(ucTest, 0);
        }

        {
            unsigned char ucTest = 0, ucTestHex = 0;
            char acTestBuffer[uTestBufferLength], acTestBufferHex[uTestBufferLength];
            Asura_PrintfToBfr(acTestBuffer, "%d", uTestBufferLength, true, 256);
            Asura_PrintfToBfr(acTestBufferHex, "0x%08x", uTestBufferLength, true, 256);
            ASURA_UNITTEST_CHECK(Asura_StringUtil::GetIntegralValue< unsigned char >( acTestBuffer, &ucTest, false ) == false);
            ASURA_UNITTEST_CHECK(Asura_StringUtil::GetIntegralValue< unsigned char >( acTestBufferHex, &ucTestHex, false ) == false);
            ASURA_UNITTEST_CHECK_EQUAL(ucTest, 0);
            ASURA_UNITTEST_CHECK_EQUAL(ucTestHex, 0);
        }
        evilg_bStringUnitTestExpectsFail = false;

        {
            unsigned char ucTest = 0, ucTestHex = 0;
            char acTestBuffer[uTestBufferLength], acTestBufferHex[uTestBufferLength];
            Asura_PrintfToBfr(acTestBuffer, "%d", uTestBufferLength, true, 255);
            Asura_PrintfToBfr(acTestBufferHex, "0x%08x", uTestBufferLength, true, 255);
            ASURA_UNITTEST_CHECK(Asura_StringUtil::GetIntegralValue< unsigned char >( acTestBuffer, &ucTest, false ));
            ASURA_UNITTEST_CHECK(Asura_StringUtil::GetIntegralValue< unsigned char >( acTestBufferHex, &ucTestHex, false ));
            ASURA_UNITTEST_CHECK_EQUAL(ucTest, 255);
            ASURA_UNITTEST_CHECK_EQUAL(ucTestHex, 255);
        }
    }

}
// match: 0x0139A690
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void StringGeneralTestsTest::PerformTest() {
    const char *const szTestString = "Australia";
    Asura_String xString(szTestString);
    ASURA_UNITTEST_CHECK_HEX_EQUAL(0x37AA8980, Asura_GetHashID(szTestString));
    ASURA_UNITTEST_CHECK_HEX_EQUAL(0x4B18F628, Asura_GetHashID("Gibraltar"));
    ASURA_UNITTEST_CHECK_HEX_EQUAL(0x18CC6, Asura_GetHashID("foo"));
    ASURA_UNITTEST_CHECK_HEX_EQUAL(0xD771C5F2, Asura_ConcatenateHashID(0x18CC6, "foo2"));
    ASURA_UNITTEST_CHECK_HEX_EQUAL(Asura_GetHashID("blahbar"), Asura_ConcatenateHashID(Asura_GetHashID("blah"), "bar"));
    ASURA_UNITTEST_CHECK(( Asura_StringUtil::Contains( szTestString, "tra" ) == true ));
    ASURA_UNITTEST_CHECK(( Asura_StringUtil::Contains( szTestString, "jake" ) == false ));
    ASURA_UNITTEST_CHECK(( Asura_StringUtil::Contains( szTestString, "aUsTr" ) == false ));
    ASURA_UNITTEST_CHECK(( Asura_StringUtil::Contains_CaseInsensitive( szTestString, "aUsTr" ) == true ));
    ASURA_UNITTEST_CHECK(( Asura_StringUtil::Contains_CaseInsensitive( szTestString, "jake" ) == false ));
    ASURA_UNITTEST_CHECK(( xString.Contains( "tra" ) == true ));
    ASURA_UNITTEST_CHECK(( xString.Contains( "jake" ) == false ));
    float fValue;
    int iValue;
    Asura_StringUtil::GetFloatValue("-4.0", &fValue);
    ASURA_UNITTEST_CHECK_EQUAL(-4.0f, fValue);
    Asura_StringUtil::GetFloatValue("4.5", &fValue);
    ASURA_UNITTEST_CHECK_EQUAL(4.5f, fValue);
    Asura_StringUtil::GetIntValue("4", &iValue);
    ASURA_UNITTEST_CHECK_EQUAL(4, iValue);
    Asura_StringUtil::GetIntValue("-4", &iValue);
    ASURA_UNITTEST_CHECK_EQUAL(-4, iValue);

    {
        Asura_String xCmpTestStr;
        ASURA_UNITTEST_CHECK((0 == xCmpTestStr.Compare(NULL)));
        ASURA_UNITTEST_CHECK((0 == xCmpTestStr.Compare("")));
        ASURA_UNITTEST_CHECK((0 != xCmpTestStr.Compare("Fred")));
    }

    {
        Asura_String xCmpTestStr("");
        ASURA_UNITTEST_CHECK((0 == xCmpTestStr.Compare(NULL)));
        ASURA_UNITTEST_CHECK((0 == xCmpTestStr.Compare("")));
        ASURA_UNITTEST_CHECK((0 != xCmpTestStr.Compare("Fred")));
    }

    {
        Asura_String xCmpTestStr("George");
        ASURA_UNITTEST_CHECK((0 != xCmpTestStr.Compare(NULL)));
        ASURA_UNITTEST_CHECK((0 != xCmpTestStr.Compare("")));
        ASURA_UNITTEST_CHECK((0 != xCmpTestStr.Compare("Fred")));
        ASURA_UNITTEST_CHECK((0 == xCmpTestStr.Compare("George")));
    }

    {
        Asura_String xExtTestStr("foo.bar");
        ASURA_UNITTEST_CHECK(xExtTestStr.EqualsIgnoringExtension("foo.baz") == true);
    }
}
// match: 0x0139BD10
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void StringBufferGeneralTestsTest::PerformTest() {
    Asura_String xTestString("Australia.guff");
    Asura_StringBuffer<64> xTest1(xTestString.GetString());

    ASURA_UNITTEST_CHECK(( Asura_StringUtil::Contains( xTest1.GetString(), xTestString.GetString() ) == true ));

    ASURA_UNITTEST_CHECK(( xTest1.GetLength() == xTestString.GetLength() ));
    ASURA_UNITTEST_CHECK(( xTest1.GetMaxLength() == 64 ));

    ASURA_UNITTEST_CHECK(( xTest1.GetHash() == xTestString.GetHash() ));
    ASURA_UNITTEST_CHECK(( xTest1.GetHash_IgnoreExtension() == xTestString.GetHash_IgnoreExtension() ));

    ASURA_UNITTEST_CHECK(( xTest1.IsBlank() == false ));
    xTest1.MakeBlank();
    ASURA_UNITTEST_CHECK(( xTest1.IsBlank() == true ));

    xTest1 = "Australia64";
    ASURA_UNITTEST_CHECK(( xTest1[0] == 'A' ));
    const Asura_StringBuffer<256> xTestC("Australia64");
    const char &cA = xTestC[2];
    ASURA_UNITTEST_CHECK(( cA == 's' ));

    Asura_StringBuffer<8> xTest8;
    xTest8 = "Australia64";
    ASURA_UNITTEST_CHECK(( xTest8[6] == 'l' ));

    xTest8 += "help";

    xTest8 = "Fake";
    xTest8 += "Overrun";


    Asura_StringBuffer<16> xTest16;
    xTest16 += 1234567890;
    ASURA_UNITTEST_CHECK(xTest16 == "1234567890");
    xTest16 += 123456;
    ASURA_UNITTEST_CHECK(xTest16 == "123456789012345");
    xTest16.MakeBlank();
    xTest16 += -1234567890;
    ASURA_UNITTEST_CHECK(xTest16 == "-1234567890");
    xTest16.MakeBlank();
    xTest16 += -0.0000012f;
    ASURA_UNITTEST_CHECK(xTest16 == "-0.000001");
    xTest16.MakeBlank();
    xTest16 += "1234567890";
    ASURA_UNITTEST_CHECK(xTest16 == "1234567890");
    xTest16 += "123456";
    ASURA_UNITTEST_CHECK(xTest16 == "123456789012345");


    xTest16 = "operator+";
    Asura_StringBuffer<16> xTest16b = xTest16 + "char*";
    ASURA_UNITTEST_CHECK(xTest16b == "operator+char*");

    Asura_StringBuffer<256> xTest2("AustraliaShort.guff");
    ASURA_UNITTEST_CHECK(( xTest2.CompareIgnoringExtension( "australiaShort.notguff" ) == 0 ));
    ASURA_UNITTEST_CHECK(( xTest2.EqualsIgnoringExtension( "australiaShort.notguff" ) == true ));
    ASURA_UNITTEST_CHECK(( xTest2.LessThanIgnoringExtension( "australiaShorz.notguff" ) == true ));
    ASURA_UNITTEST_CHECK(( xTest2.GreaterThanIgnoringExtension( "AustraliaShora.notguff" ) == true ));

    ASURA_UNITTEST_CHECK(( xTest2.EqualsIgnoringExtension( "AustraliaShort" ) == false ));


    ASURA_UNITTEST_CHECK(( xTest2.EqualsIgnoringExtension( "australiaShort", false ) == false ));

    ASURA_UNITTEST_CHECK(( xTest2.Compare( "australiashort" ) != 0 ));
    ASURA_UNITTEST_CHECK(( xTest2.Compare( "australiashort.guff" ) == 0 ));

    ASURA_UNITTEST_CHECK(( xTest2.Compare( "AustraliaShort", false ) != 0 ));
    ASURA_UNITTEST_CHECK(( xTest2.Compare( "AustraliaShort.guff", false ) == 0 ));

    ASURA_UNITTEST_CHECK(( xTest2 < "AustraliaShort.gufz" ));
    ASURA_UNITTEST_CHECK(( xTest2 > "AustraliaShort.gufa" ));

    ASURA_UNITTEST_CHECK(( xTest2 == "AustraliaShort.guff" ));
    ASURA_UNITTEST_CHECK(( xTest2 != "Jake.guff" ));

    Asura_StringBuffer<2048> xTest3("AustraliaLong");
    ASURA_UNITTEST_CHECK(( xTest3.StartsWith( "aus" ) == true ));
    ASURA_UNITTEST_CHECK(( xTest3.StartsWith( "aus", false ) == false ));
    ASURA_UNITTEST_CHECK(( xTest3.StartsWith( "Aus", false ) == true ));

    ASURA_UNITTEST_CHECK(( xTest3.EndsWith( "long" ) == true ));
    ASURA_UNITTEST_CHECK(( xTest3.EndsWith( "long", false ) == false ));
    ASURA_UNITTEST_CHECK(( xTest3.EndsWith( "Long", false ) == true ));

    ASURA_UNITTEST_CHECK(( xTest3.Contains( "liaL" ) == true ));

    ASURA_UNITTEST_CHECK(( xTest3.Contains( "alon" ) == false ));

    int iPlace;
    ASURA_UNITTEST_CHECK(( xTest3.Contains( "tral", &iPlace ) == true ));
    ASURA_UNITTEST_CHECK(( iPlace == 3 ));

    xTest3.MakeLowercase();
    ASURA_UNITTEST_CHECK(( xTest3.Compare( "australialong", false ) == 0 ));
    xTest3.MakeUppercase();
    ASURA_UNITTEST_CHECK(( xTest3.Compare( "AUSTRALIALONG", false ) == 0 ));

    Asura_StringBuffer<256> xFullname("c:/test/him/her/jake.asr");
    Asura_StringBuffer<256> xPath;
    Asura_StringBuffer<256> xFilename;
    Asura_StringBuffer<256> xExtension;

    xPath.MakeBlank();
    xFilename.MakeBlank();
    xExtension.MakeBlank();
    xFullname.SplitFilename(&xPath, &xFilename, &xExtension);
    ASURA_UNITTEST_CHECK(( xPath == "c:/test/him/her" ));
    ASURA_UNITTEST_CHECK(( xFilename == "jake" ));
    ASURA_UNITTEST_CHECK(( xExtension == "asr" ));

    xPath.MakeBlank();
    xFilename.MakeBlank();
    xExtension.MakeBlank();
    xFullname.SplitFilename(NULL, &xFilename, &xExtension);
    ASURA_UNITTEST_CHECK(( xFilename == "jake" ));
    ASURA_UNITTEST_CHECK(( xExtension == "asr" ));

    xPath.MakeBlank();
    xFilename.MakeBlank();
    xExtension.MakeBlank();
    xFullname.SplitFilename(NULL, NULL, &xExtension);
    ASURA_UNITTEST_CHECK(( xExtension == "asr" ));

    xPath.MakeBlank();
    xFilename.MakeBlank();
    xExtension.MakeBlank();
    xFullname.SplitFilename(&xPath, NULL, NULL);
    ASURA_UNITTEST_CHECK(( xPath == "c:/test/him/her" ));

    xFullname.Truncate(4);
    ASURA_UNITTEST_CHECK(( xFullname.GetLength() == 4 ));

    xFullname.Truncate(xFullname.GetMaxLength() + 10);
    xFullname.Truncate(static_cast<unsigned int>(-10));

    xFullname = "c:/test/him/her/jake.asr";
    xFullname.ReplaceAllChars('/', '\\');
    ASURA_UNITTEST_CHECK(( xFullname == "c:\\test\\him\\her\\jake.asr" ));

    Asura_StringBuffer<16> xString16;
    xString16 = "Start End Here Goes\t\t\t\t\t\t\t";
    xString16.StripWhitespace(3);
    ASURA_UNITTEST_CHECK(( xString16 == "Start End Here" ));

    xString16 = "\t\t\t\t\t\t Start End Here Goes\t\t\t\t\t\t\t";
    xString16.StripWhitespace(3);
    ASURA_UNITTEST_CHECK(( xString16 == "Start En" ));

    xString16.Copy("Help me");
    ASURA_UNITTEST_CHECK(( xString16 == "Help me" ));

    xString16.NCopy("Help me", 4);
    ASURA_UNITTEST_CHECK(( xString16 == "Help" ));

    xString16.Cat(" me");
    ASURA_UNITTEST_CHECK(( xString16 == "Help me" ));

    xString16.Cat('J');
    ASURA_UNITTEST_CHECK(( xString16 == "Help meJ" ));

    xString16 = "true";
    bool bValue;
    ASURA_UNITTEST_CHECK(( xString16.GetBoolValue( &bValue ) == true ));
    ASURA_UNITTEST_CHECK(( bValue == true ));

    xString16 = "0";
    ASURA_UNITTEST_CHECK(( xString16.GetBoolValue( &bValue ) == true ));
    ASURA_UNITTEST_CHECK(( bValue == false ));

    xString16 = "jake";
    ASURA_UNITTEST_CHECK(( xString16.GetBoolValue( &bValue ) == false ));

    xString16 = "666.0f";
    float fValue;
    ASURA_UNITTEST_CHECK(( xString16.GetFloatValue( &fValue ) == true ));
    ASURA_UNITTEST_CHECK(( fValue == 666.0f ));

    xString16 = "12345";
    int iValue;
    ASURA_UNITTEST_CHECK(( xString16.GetIntValue( &iValue ) == true ));
    ASURA_UNITTEST_CHECK(( iValue == 12345 ));

    xString16 = "0xDEADBEAF";
    ASURA_UNITTEST_CHECK(( xString16.GetIntValue( &iValue ) == true ));
    ASURA_UNITTEST_CHECK(( iValue == (int)0xDEADBEAF ));

    xString16 = "DEADBEAF";
    ASURA_UNITTEST_CHECK(( xString16.GetIntValue( &iValue, true ) == true ));
    ASURA_UNITTEST_CHECK(( iValue == (int)0xDEADBEAF ));

    ASURA_UNITTEST_CHECK(( xString16.FindChar( 'E' ) == 1 ));
    ASURA_UNITTEST_CHECK(( xString16.ReverseFindChar( 'E' ) == 5 ));

    ASURA_UNITTEST_CHECK(( xString16.FindChar( 'D' ) == 0 ));
    ASURA_UNITTEST_CHECK(( xString16.ReverseFindChar( 'F' ) == 7 ));

    ASURA_UNITTEST_CHECK(( xString16.FindChar( 'Z' ) == -1 ));
    ASURA_UNITTEST_CHECK(( xString16.ReverseFindChar( 'Z' ) == -1 ));

    xString16.MakeBlank();
    ASURA_UNITTEST_CHECK(( xString16.FindChar( 'D' ) == -1 ));
    ASURA_UNITTEST_CHECK(( xString16.ReverseFindChar( 'F' ) == -1 ));

    xString16.Print("%s=%d", "j", 10);
    ASURA_UNITTEST_CHECK(( xString16 == "j=10" ));

    xString16.CatPrint(" Thea=15");
    ASURA_UNITTEST_CHECK(( xString16 == "j=10 Thea=15" ));

    xString16.CatPrint(" Rowan=6");
    ASURA_UNITTEST_CHECK(( xString16 == "j=10 Thea=15 Ro" ));

    Asura_StringBuffer<256> xStringBuffer("Jim's Streaming Masterclass");
    Asura_Chunk_Memory_Stream xStream(256, true); xStream << xStringBuffer;

    xStream.SetPosition(0);
    Asura_String xString; xStream >> xString;
    ASURA_UNITTEST_CHECK(( xString == "Jim's Streaming Masterclass"));

    xStream.SetPosition(0);
    Asura_StringBuffer<256> xStringBuffer2; xStream >> xStringBuffer2;
    ASURA_UNITTEST_CHECK(( xStringBuffer2 == "Jim's Streaming Masterclass"));
}

// data: 0x01E5CA64
StringGeneralTestsTest StringGeneralTestsInstance;
// data: 0x01E5CA7C
StringBufferGeneralTestsTest StringBufferGeneralTestsInstance;
