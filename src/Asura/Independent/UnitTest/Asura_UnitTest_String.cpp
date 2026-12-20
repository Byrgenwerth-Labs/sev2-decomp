#include "UnitTest/Asura_UnitTest.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/Asura_Maths.h"

// data: 0x01E5CA48
bool evilg_Asura_UnitTest_String;
// data: 0x01E5CA49
bool evilg_bStringUnitTestExpectsFail;

// vtable: 0x019B85DC
class Asura_StringUtilGeneralTestsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x013A3120
    Asura_StringUtilGeneralTestsTest() : PARENT("Asura_StringUtil: GeneralTests") {}
protected:
    virtual void PerformTest();
};

// vtable: 0x019B8610
class StringGeneralTestsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x013A3270
    StringGeneralTestsTest() : PARENT("String: GeneralTests") {}
protected:
    virtual void PerformTest();
};

// vtable: 0x019B8638
class StringBufferGeneralTestsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    // match: 0x013A33C0
    StringBufferGeneralTestsTest() : PARENT("StringBuffer: GeneralTests") {}
protected:
    virtual void PerformTest();
};
// data: 0x01E5CA4C
Asura_StringUtilGeneralTestsTest Asura_StringUtilGeneralTestsInstance; // dynamic initializer 0x018D9330
// pdbx: overlap: the first line entry of Asura_StringUtilGeneralTestsTest::PerformTest is line 34, but line 35 is the first free one
// match: 0x013953E0
// stop: incomplete: partial lift
// Asura_StringUtilGeneralTestsTest::PerformTest
void Asura_StringUtilGeneralTestsTest::PerformTest()
{
    // pdbx: partial lift (328 of 4141 instructions unrecognised)
    int iTest;
    bool bFound;
    unsigned int uTestStart;
    unsigned int uTestLen;
    unsigned int uCharsWritten;
    const char *szGoodbye;
    const char *szYay;
    char acBuffer[6];
    const char *szHelloCaps;
    const char *szHello;
    wchar_t awcBuffer[6];
    const wchar_t *wszYay;
    const wchar_t *wszGoodbye;
    const wchar_t *wszHello;
    const wchar_t *wszHelloCaps;
    unsigned int uNewLength;
    const unsigned int uTestBufferLength = 11u;
    signed char cTestHex;
    char acTestBuffer[uTestBufferLength];
    signed char cTest;
    char acTestBufferHex[uTestBufferLength];
    unsigned char ucTest;
    unsigned char ucTestHex;
    iTest = Asura_StringUtil::CountInstancesOfString("*****test**hello***f", "***");
    if (iTest != 2) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 2, Asura_String("( iTest == 2 )")));
    }
    iTest = Asura_StringUtil::CountInstancesOfString("test-|-moretest-|-|-|-", "-|-");
    if (iTest != 3) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 4, Asura_String("( iTest == 3 )")));
    }
    iTest = Asura_StringUtil::CountInstancesOfString("testBbtestbBBbbbB", "b");
    if (iTest != 5) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 6, Asura_String("( iTest == 5 )")));
    }
    uTestStart = 0u;
    uTestLen = 0u;
    bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", "*", 1u, 0u, uTestStart, uTestLen);
    if (bFound && uTestStart == 0u) {
        if (uTestLen != 4u) {
            m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 11, Asura_String("( bFound && uTestStart == 0 && uTestLen == 4 )")));
        }
        bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", "*", 1u, 1u, uTestStart, uTestLen);
        if (bFound && uTestStart == 5u) {
            if (uTestLen != 5u) {
                m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 13, Asura_String("( bFound && uTestStart == 5 && uTestLen == 5 )")));
            }
            bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", "*", 1u, 2u, uTestStart, uTestLen);
            if (bFound && uTestStart == 11u) {
                if (uTestLen != 5u) {
                    m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 15, Asura_String("( bFound && uTestStart == 11 && uTestLen == 5 )")));
                }
                bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", "*", 1u, 3u, uTestStart, uTestLen);
                if (bFound) {
                    m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 17, Asura_String("( !bFound )")));
                }
                bFound = Asura_StringUtil::FindStringPartByIndex("test", "*", 1u, 0u, uTestStart, uTestLen);
                if (bFound && uTestStart == 0u) {
                    if (uTestLen != 4u) {
                        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 20, Asura_String("( bFound && uTestStart == 0 && uTestLen == 4)")));
                    }
                    bFound = Asura_StringUtil::FindStringPartByIndex("test", "*", 1u, 1u, uTestStart, uTestLen);
                    if (bFound) {
                        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 23, Asura_String("( !bFound )")));
                    }
                    bFound = Asura_StringUtil::FindStringPartByIndex("test", "12345", 5u, 0u, uTestStart, uTestLen);
                    if (bFound && uTestStart == 0u) {
                        if (uTestLen != 4u) {
                            m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 27, Asura_String("( bFound && uTestStart == 0 && uTestLen == 4)")));
                        }
                        bFound = Asura_StringUtil::FindStringPartByIndex("test", "12345", 5u, 1u, uTestStart, uTestLen);
                        if (bFound) {
                            m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 29, Asura_String("( !bFound)")));
                        }
                        bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", '*', 0u, uTestStart, uTestLen);
                        if (bFound && uTestStart == 0u) {
                            if (uTestLen != 4u) {
                                m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 33, Asura_String("( bFound && uTestStart == 0 && uTestLen == 4 )")));
                            }
                            bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", '*', 1u, uTestStart, uTestLen);
                            if (bFound && uTestStart == 5u) {
                                if (uTestLen != 5u) {
                                    m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 35, Asura_String("( bFound && uTestStart == 5 && uTestLen == 5 )")));
                                }
                                bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", '*', 2u, uTestStart, uTestLen);
                                if (bFound && uTestStart == 11u) {
                                    if (uTestLen != 5u) {
                                        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 37, Asura_String("( bFound && uTestStart == 11 && uTestLen == 5 )")));
                                    }
                                    bFound = Asura_StringUtil::FindStringPartByIndex("test*test2*test3", '*', 3u, uTestStart, uTestLen);
                                    if (bFound) {
                                        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 39, Asura_String("( !bFound )")));
                                    }
                                    bFound = Asura_StringUtil::FindStringPartByIndex("test", '*', 0u, uTestStart, uTestLen);
                                    if (bFound && uTestStart == 0u) {
                                        if (uTestLen != 4u) {
                                            m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 42, Asura_String("( bFound && uTestStart == 0 && uTestLen == 4)")));
                                        }
                                        bFound = Asura_StringUtil::FindStringPartByIndex("test", '*', 1u, uTestStart, uTestLen);
                                        if (bFound) {
                                            m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 45, Asura_String("( !bFound )")));
                                        }
                                        bFound = Asura_StringUtil::FindStringPartByIndex("t", 42, 0u, uTestStart, uTestLen);
                                        if (bFound && uTestStart == 0u) {
                                            if (uTestLen != 4u) {
                                                m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 49, Asura_String("( bFound && uTestStart == 0 && uTestLen == 4 )")));
                                            }
                                            bFound = Asura_StringUtil::FindStringPartByIndex("t", 42, 1u, uTestStart, uTestLen);
                                            if (bFound && uTestStart == 5u) {
                                                if (uTestLen != 5u) {
                                                    m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 51, Asura_String("( bFound && uTestStart == 5 && uTestLen == 5 )")));
                                                }
                                                bFound = Asura_StringUtil::FindStringPartByIndex("t", 42, 2u, uTestStart, uTestLen);
                                                if (bFound && uTestStart == 11u) {
                                                    if (uTestLen != 5u) {
                                                        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 53, Asura_String("( bFound && uTestStart == 11 && uTestLen == 5 )")));
                                                    }
                                                    bFound = Asura_StringUtil::FindStringPartByIndex("t", 42, 3u, uTestStart, uTestLen);
                                                    if (bFound) {
                                                        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 34 + 55, Asura_String("( !bFound )")));
                                                    }
                                                    bFound = Asura_StringUtil::FindStringPartByIndex("t", 42, 0u, uTestStart, uTestLen);
                                                    if (bFound && uTestStart == 0u) {
                                                        
                                                        bFound = Asura_StringUtil::FindStringPartByIndex("t", 42, 1u, uTestStart, uTestLen);
                                                        
                                                        bFound = Asura_StringUtil::FindStringPartByIndex("ThisIsATestAndItIsAwesome", "Is", 2u, 0u, uTestStart, uTestLen);
                                                        if (bFound && uTestStart == 0u) {
                                                            
                                                            bFound = Asura_StringUtil::FindStringPartByIndex("ThisIsATestAndItIsAwesome", "Is", 2u, 1u, uTestStart, uTestLen);
                                                            if (bFound && uTestStart == 6u) {
                                                                
                                                                bFound = Asura_StringUtil::FindStringPartByIndex("ThisIsATestAndItIsAwesome", "Is", 2u, 2u, uTestStart, uTestLen);
                                                                if (bFound && uTestStart == 18u) {
                                                                    
                                                                    bFound = Asura_StringUtil::FindStringPartByIndex("ThisIsATestAndItIsAwesome", "Is", 2u, 3u, uTestStart, uTestLen);
                                                                    
                                                                    bFound = Asura_StringUtil::FindStringPartByIndex("Test", "Test", 4u, 0u, uTestStart, uTestLen);
                                                                    if (bFound && uTestStart == 0u) {
                                                                        
                                                                        bFound = Asura_StringUtil::FindStringPartByIndex("Test", "Test", 4u, 1u, uTestStart, uTestLen);
                                                                        if (bFound && uTestStart == 4u) {
                                                                            
                                                                            bFound = Asura_StringUtil::FindStringPartByIndex("Test", "Test", 4u, 2u, uTestStart, uTestLen);
                                                                            
                                                                            szHello = "hello";
                                                                            szHelloCaps = "Hello";
                                                                            szGoodbye = "goodbye";
                                                                            szYay = "Yay!";
                                                                            uCharsWritten = Asura_StringUtil::Copy(acBuffer, szHello, 6u);
                                                                            
                                                                            
                                                                            uCharsWritten = Asura_StringUtil::Copy(acBuffer, szGoodbye, 6u);
                                                                            
                                                                            
                                                                            uCharsWritten = Asura_StringUtil::Copy(acBuffer, szYay, 6u);
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            wszHello = L"Hello";
                                                                            wszHelloCaps = L"HELLO";
                                                                            wszGoodbye = L"Goodbye";
                                                                            wszYay = L"Yay";
                                                                            uCharsWritten = Asura_StringUtil::Copy(awcBuffer, wszHello, 6u);
                                                                            
                                                                            
                                                                            uCharsWritten = Asura_StringUtil::Copy(awcBuffer, wszGoodbye, 6u);
                                                                            
                                                                            
                                                                            uCharsWritten = Asura_StringUtil::Copy(awcBuffer, wszYay, 6u);
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            szHello = "hi";
                                                                            szGoodbye = "bye";
                                                                            Asura_StringUtil::Copy(acBuffer, szHello, 6u);
                                                                            uNewLength = Asura_StringUtil::Concatenate(acBuffer, szHello, 6u);
                                                                            
                                                                            
                                                                            Asura_StringUtil::Copy(acBuffer, szHello, 6u);
                                                                            uNewLength = Asura_StringUtil::Concatenate(acBuffer, szGoodbye, 6u);
                                                                            
                                                                            
                                                                            uNewLength = Asura_StringUtil::Concatenate(acBuffer, szGoodbye, 6u);
                                                                            
                                                                            
                                                                            Asura_StringUtil::Copy(acBuffer, szGoodbye, 6u);
                                                                            uNewLength = Asura_StringUtil::Concatenate(acBuffer, szGoodbye, 6u);
                                                                            
                                                                            
                                                                            wszHello = L"Hello";
                                                                            wszGoodbye = L"b";
                                                                            Asura_StringUtil::Copy(awcBuffer, wszHello, 6u);
                                                                            uNewLength = Asura_StringUtil::Concatenate(awcBuffer, wszHello, 6u);
                                                                            
                                                                            
                                                                            Asura_StringUtil::Copy(awcBuffer, wszHello, 6u);
                                                                            uNewLength = Asura_StringUtil::Concatenate(awcBuffer, wszGoodbye, 6u);
                                                                            
                                                                            
                                                                            uNewLength = Asura_StringUtil::Concatenate(awcBuffer, wszGoodbye, 6u);
                                                                            
                                                                            
                                                                            Asura_StringUtil::Copy(awcBuffer, wszGoodbye, 6u);
                                                                            uNewLength = Asura_StringUtil::Concatenate(awcBuffer, wszGoodbye, 6u);
                                                                            
                                                                            
                                                                            
                                                                            evilg_bStringUnitTestExpectsFail = true;
                                                                            cTestHex = '\0';
                                                                            
                                                                            
                                                                            cTest = '\0';
                                                                            Asura_PrintfToBfr(acTestBuffer, "%d", 11u, true, 0xFFFFFF7F);
                                                                            
                                                                            
                                                                            cTest = '\0';
                                                                            Asura_PrintfToBfr(acTestBuffer, "%d", 11u, true, 128);
                                                                            
                                                                            
                                                                            evilg_bStringUnitTestExpectsFail = false;
                                                                            cTest = '\0';
                                                                            cTestHex = '\0';
                                                                            Asura_PrintfToBfr(acTestBuffer, "%d", 11u, true, -128);
                                                                            Asura_PrintfToBfr(acTestBufferHex, "0x%08x", 11u, true, -128);
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            cTest = '\0';
                                                                            cTestHex = '\0';
                                                                            Asura_PrintfToBfr(acTestBuffer, "%d", 11u, true, 127);
                                                                            Asura_PrintfToBfr(acTestBufferHex, "0x%08x", 11u, true, 127);
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            evilg_bStringUnitTestExpectsFail = true;
                                                                            ucTest = 0;
                                                                            
                                                                            
                                                                            ucTest = 0;
                                                                            Asura_PrintfToBfr(acTestBuffer, "%d", 11u, true, 0xFFFFFF00);
                                                                            
                                                                            
                                                                            ucTest = 0;
                                                                            ucTestHex = 0;
                                                                            Asura_PrintfToBfr(acTestBuffer, "%d", 11u, true, 256);
                                                                            Asura_PrintfToBfr(acTestBufferHex, "0x%08x", 11u, true, 256);
                                                                            
                                                                            
                                                                            
                                                                            
                                                                            evilg_bStringUnitTestExpectsFail = false;
                                                                            ucTest = 0;
                                                                            ucTestHex = 0;
                                                                            Asura_PrintfToBfr(acTestBuffer, "%d", 11u, true, 255);
                                                                            Asura_PrintfToBfr(acTestBufferHex, "0x%08x", 11u, true, 255);
                                                                            
                                                                            
                                                                            
                                                                            
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 318
// pdbx: overlap: the first line entry of StringGeneralTestsTest::StringGeneralTestsTest is line 320, but line 739 is the first free one
// data: 0x01E5CA64
StringGeneralTestsTest StringGeneralTestsInstance; // dynamic initializer 0x018D9390
// pdbx: overlap: the first line entry of StringGeneralTestsTest::PerformTest is line 321, but line 747 is the first free one
// match: 0x0139A690
// stop: incomplete: partial lift
// StringGeneralTestsTest::PerformTest
void StringGeneralTestsTest::PerformTest()
{
    // pdbx: partial lift (54 of 1120 instructions unrecognised)
    const char *const szTestString = "Australia";
    float fValue;
    int iValue;
    
    Asura_String xString(szTestString);
    if (Asura_GetHashID(szTestString) != 0x37AA8980) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 3, HexStringFrom(0x37AA8980), HexStringFrom(Asura_GetHashID(szTestString))));
    }
    if (Asura_GetHashID("Gibraltar") != 0x4B18F628) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 4, HexStringFrom(0x4B18F628), HexStringFrom(Asura_GetHashID("Gibraltar"))));
    }
    if (Asura_GetHashID("foo") != 0x18CC6) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 5, HexStringFrom(0x18CC6), HexStringFrom(Asura_GetHashID("foo"))));
    }
    if (Asura_ConcatenateHashID(0x18CC6, "foo2") != 0xD771C5F2) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 6, HexStringFrom(0xD771C5F2), HexStringFrom(Asura_ConcatenateHashID(0x18CC6, "foo2"))));
    }
    if (Asura_GetHashID("blahbar") != Asura_ConcatenateHashID(Asura_GetHashID("blah"), "bar")) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 7, HexStringFrom(Asura_GetHashID("blahbar")), HexStringFrom(Asura_ConcatenateHashID(Asura_GetHashID("blah"), "bar"))));
    }
    if (!Asura_StringUtil::Contains(szTestString, "tra", NULL)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 8, Asura_String("( Asura_StringUtil::Contains( szTestString, \"tra\" ) == true )")));
    }
    if (Asura_StringUtil::Contains(szTestString, "jake", NULL)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 9, Asura_String("( Asura_StringUtil::Contains( szTestString, \"jake\" ) == false )")));
    }
    if (Asura_StringUtil::Contains(szTestString, "aUsTr", NULL)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 10, Asura_String("( Asura_StringUtil::Contains( szTestString, \"aUsTr\" ) == false )")));
    }
    if (!Asura_StringUtil::Contains_CaseInsensitive(szTestString, "aUsTr", NULL)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 11, Asura_String("( Asura_StringUtil::Contains_CaseInsensitive( szTestString, \"aUsTr\" ) == true )")));
    }
    if (Asura_StringUtil::Contains_CaseInsensitive(szTestString, "jake", NULL)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 12, Asura_String("( Asura_StringUtil::Contains_CaseInsensitive( szTestString, \"jake\" ) == false )")));
    }
    if (!xString.Contains("tra", NULL)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 13, Asura_String("( xString.Contains( \"tra\" ) == true )")));
    }
    if (xString.Contains("jake", NULL)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 14, Asura_String("( xString.Contains( \"jake\" ) == false )")));
    }
    Asura_StringUtil::GetFloatValue("-4.0", &fValue);
    if (-4.0f != fValue) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 18, StringFrom(-4.0f), StringFrom(fValue)));
    }
    Asura_StringUtil::GetFloatValue("4.5", &fValue);
    if (4.5f != fValue) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 20, StringFrom(4.5f), StringFrom(fValue)));
    }
    Asura_StringUtil::GetIntValue("4", &iValue, false);
    if (iValue != 4) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 22, StringFrom(4), StringFrom(iValue)));
    }
    Asura_StringUtil::GetIntValue("-4", &iValue, false);
    if (iValue != -4) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 24, StringFrom(-4), StringFrom(iValue)));
    }
    Asura_String xCmpTestStr;
    if (xCmpTestStr.Compare(NULL, true)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 28, Asura_String("(0 == xCmpTestStr.Compare(NULL))")));
    }
    if (xCmpTestStr.Compare("", true)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 321 + 29, Asura_String("(0 == xCmpTestStr.Compare(\"\"))")));
    }
    
    Asura_String xCmpTestStr2("");
    
    
    
    Asura_String xCmpTestStr3("George");
    
    
    
    
    Asura_String xExtTestStr("foo.bar");
    
} // pdbx: the closing brace's line entry is line 373
// pdbx: overlap: the first line entry of StringBufferGeneralTestsTest::StringBufferGeneralTestsTest is line 375, but line 893 is the first free one
// data: 0x01E5CA7C
StringBufferGeneralTestsTest StringBufferGeneralTestsInstance; // dynamic initializer 0x018D93F0
// pdbx: overlap: the first line entry of StringBufferGeneralTestsTest::PerformTest is line 376, but line 901 is the first free one
// match: 0x0139BD10
// stop: incomplete: partial lift
// StringBufferGeneralTestsTest::PerformTest
void StringBufferGeneralTestsTest::PerformTest()
{
    // pdbx: partial lift (276 of 3204 instructions unrecognised)
    char cA;
    bool bValue;
    int iPlace;
    float fValue;
    int iValue;
    Asura_String xTestString("Australia.guff");
    Asura_StringBuffer<64> xTest1(xTestString.GetString());
    if (!Asura_StringUtil::Contains(xTest1.GetString(), xTestString.GetString(), NULL)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 4, Asura_String("( Asura_StringUtil::Contains( xTest1.GetString(), xTestString.GetString() ) == true )")));
    }
    if (xTest1.GetLength() != xTestString.GetLength()) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 6, Asura_String("( xTest1.GetLength() == xTestString.GetLength() )")));
    }
    if (xTest1.GetMaxLength() != 64u) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 7, Asura_String("( xTest1.GetMaxLength() == 64 )")));
    }
    if (xTest1.GetHash() != xTestString.GetHash()) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 9, Asura_String("( xTest1.GetHash() == xTestString.GetHash() )")));
    }
    if (xTest1.GetHash_IgnoreExtension() != xTestString.GetHash_IgnoreExtension()) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 10, Asura_String("( xTest1.GetHash_IgnoreExtension() == xTestString.GetHash_IgnoreExtension() )")));
    }
    if (xTest1.IsBlank()) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 12, Asura_String("( xTest1.IsBlank() == false )")));
    }
    xTest1.MakeBlank();
    if (!xTest1.IsBlank()) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 14, Asura_String("( xTest1.IsBlank() == true )")));
    }
    xTest1 = "Australia64";
    xTest1[0];
    if (xTest1[0] != 'A') {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 17, Asura_String("( xTest1[0] == 'A' )")));
    }
    Asura_StringBuffer<256> xTestC("Australia64");
    cA = xTestC[2];
    if (cA != 's') {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 20, Asura_String("( cA == 's' )")));
    }
    Asura_StringBuffer<8> xTest8;
    xTest8 = "Australia64";
    xTest8[6];
    if (xTest8[6] != 'l') {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 24, Asura_String("( xTest8[6] == 'l' )")));
    }
    xTest8 += "help";
    xTest8 = "Fake";
    xTest8 += "Overrun";
    Asura_StringBuffer<16> xTest16;
    xTest16 += 0x499602D2;
    if (!(xTest16 == "1234567890")) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 34, Asura_String("xTest16 == \"1234567890\"")));
    }
    xTest16 += 0x1E240;
    if (!(xTest16 == "123456789012345")) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 36, Asura_String("xTest16 == \"123456789012345\"")));
    }
    xTest16.MakeBlank();
    xTest16 += -1234567890;
    if (!(xTest16 == "-1234567890")) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 39, Asura_String("xTest16 == \"-1234567890\"")));
    }
    xTest16.MakeBlank();
    xTest16 += -1.20000004e-06f;
    if (!(xTest16 == "-0.000001")) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 42, Asura_String("xTest16 == \"-0.000001\"")));
    }
    xTest16.MakeBlank();
    xTest16 += "1234567890";
    if (!(xTest16 == "1234567890")) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 45, Asura_String("xTest16 == \"1234567890\"")));
    }
    xTest16 += "123456";
    if (!(xTest16 == "123456789012345")) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 47, Asura_String("xTest16 == \"123456789012345\"")));
    }
    xTest16 = "operator+";
    Asura_StringBuffer<16> xTest16b = operator+<16>(xTest16, "char*");
    if (!(xTest16b == "operator+char*")) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 52, Asura_String("xTest16b == \"operator+char*\"")));
    }
    Asura_StringBuffer<256> xTest2("AustraliaShort.guff");
    if (xTest2.CompareIgnoringExtension("australiaShort.notguff", true)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 55, Asura_String("( xTest2.CompareIgnoringExtension( \"australiaShort.notguff\" ) == 0 )")));
    }
    if (!xTest2.EqualsIgnoringExtension("australiaShort.notguff", true)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 56, Asura_String("( xTest2.EqualsIgnoringExtension( \"australiaShort.notguff\" ) == true )")));
    }
    if (!xTest2.LessThanIgnoringExtension("australiaShorz.notguff", true)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 57, Asura_String("( xTest2.LessThanIgnoringExtension( \"australiaShorz.notguff\" ) == true )")));
    }
    if (!xTest2.GreaterThanIgnoringExtension("AustraliaShora.notguff", true)) {
        m_pxResult->AddFailure(Asura_UnitTest_Failure(m_xName, Asura_String("c:\\sourcecode\\asura_root\\asura\\independent\\unittest\\asura_unittest_string.cpp"), 376 + 58, Asura_String("( xTest2.GreaterThanIgnoringExtension( \"AustraliaShora.notguff\" ) == true )")));
    }
    
    
    
    
    
    
    
    
    
    
    Asura_StringBuffer<2048> xTest3("AustraliaLong");
    
    
    
    
    
    
    
    
    
    
    xTest3.MakeLowercase();
    
    xTest3.MakeUppercase();
    
    Asura_StringBuffer<256> xFullname("c:/test/him/her/jake.asr");
    Asura_StringBuffer<256> xPath;
    Asura_StringBuffer<256> xFilename;
    Asura_StringBuffer<256> xExtension;
    xPath.MakeBlank();
    xFilename.MakeBlank();
    xExtension.MakeBlank();
    xFullname.SplitFilename(&xPath, &xFilename, &xExtension);
    
    
    
    xPath.MakeBlank();
    xFilename.MakeBlank();
    xExtension.MakeBlank();
    xFullname.SplitFilename(NULL, &xFilename, &xExtension);
    
    
    xPath.MakeBlank();
    xFilename.MakeBlank();
    xExtension.MakeBlank();
    xFullname.SplitFilename(NULL, NULL, &xExtension);
    
    xPath.MakeBlank();
    xFilename.MakeBlank();
    xExtension.MakeBlank();
    xFullname.SplitFilename(&xPath, NULL, NULL);
    
    xFullname.Truncate(4u);
    
    xFullname.Truncate(xFullname.GetMaxLength() + 10);
    xFullname.Truncate(static_cast<unsigned int>(-10));
    xFullname = "c:/test/him/her/jake.asr";
    xFullname.ReplaceAllChars('/', '\\');
    
    Asura_StringBuffer<16> xString16;
    xString16 = "Start End Here Goes\t\t\t\t\t\t\t";
    xString16.StripWhitespace(3u);
    
    xString16 = "\t\t\t\t\t\t Start End Here Goes\t\t\t\t\t\t\t";
    xString16.StripWhitespace(3u);
    
    xString16.Copy("Help me");
    
    xString16.NCopy("Help me", 4u);
    
    xString16.Cat(" me");
    
    xString16.Cat('J');
    
    xString16 = "true";
    
    
    xString16 = "0";
    
    
    xString16 = "jake";
    
    xString16 = "666.0f";
    
    
    xString16 = "12345";
    
    
    xString16 = "0xDEADBEAF";
    
    
    xString16 = "DEADBEAF";
    
    
    
    
    
    
    
    
    xString16.MakeBlank();
    
    
    Asura_StringBuffer<16> xTmp16;
    xTmp16.GetBoolValue(&bValue);
    xTmp16.GetFloatValue(&fValue);
    xTmp16.GetIntValue(&iValue, false);
    iPlace = xTmp16.FindChar('D');
    iPlace = xTmp16.ReverseFindChar('F');
    xTmp16.Print("j=%d", 10);
    xTmp16.CatPrint(" Thea=%d", 15);
    ASURA_UNITTEST_CHECK(iPlace == -1);
    Asura_StringBuffer<256> xStringBuffer("Jim's Streaming Masterclass");
    ASURA_UNITTEST_CHECK(static_cast<const Asura_StringBuffer<256> &>(xStringBuffer)[0] == 'J');
    ASURA_UNITTEST_CHECK(xStringBuffer < "Z");
    ASURA_UNITTEST_CHECK(xStringBuffer > "A");
    ASURA_UNITTEST_CHECK(xStringBuffer == "Jim's Streaming Masterclass");
    ASURA_UNITTEST_CHECK(xStringBuffer != "Other");
    Asura_StringBuffer<2048> xBig("Jim's Streaming Masterclass");
    ASURA_UNITTEST_CHECK(xBig.Compare("Jim's Streaming Masterclass", true) == 0);
    ASURA_UNITTEST_CHECK(xBig.StartsWith("Jim", true));
    ASURA_UNITTEST_CHECK(xBig.EndsWith("class", true));
    ASURA_UNITTEST_CHECK(xBig.Contains("Stream", NULL));
    Asura_Chunk_Memory_Stream xStream(256u, true);
    operator<<<256>(xStream, xStringBuffer);
    xStream.SetPosition(0u);
    Asura_String xString;
    xStream >> xString;
    
    xStream.SetPosition(0u);
    Asura_StringBuffer<256> xStringBuffer2;
    operator>><256>(xStream, xStringBuffer2);
    
} // pdbx: the closing brace's line entry is line 600

// pdbx: globals the PDB places in Asura_UnitTest_String.obj (their lines are not recorded):
//   0x01E5CA48  bool evilg_Asura_UnitTest_String;
//   0x01E5CA49  bool evilg_bStringUnitTestExpectsFail;

// pdbx: functions the PDB places in Asura_UnitTest_String.obj whose lines are in other files (or that have none):
//   0x013A00D0  Asura_StringUtil::GetIntegralValue<signed char>  c:\sourcecode\asura_root\asura\independent\core\asura_string.h:886
//   0x013A07B0  Asura_StringUtil::GetIntegralValue<unsigned char>  c:\sourcecode\asura_root\asura\independent\core\asura_string.h:886
//   0x013A2730  operator+<16>  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:130
//   0x013A1AE0  Asura_StringBuffer<8>::Asura_StringBuffer<8>  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:143
//   0x013A1CD0  Asura_StringBuffer<16>::Asura_StringBuffer<16>  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:143
//   0x013A0E90  Asura_StringBuffer<64>::Asura_StringBuffer<64>  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:156
//   0x013A1160  Asura_StringBuffer<256>::Asura_StringBuffer<256>  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:156
//   0x013A2820  Asura_StringBuffer<2048>::Asura_StringBuffer<2048>  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:156
//   0x013A2DA0  Asura_StringBuffer<256>::GetString  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:188
//   0x013A0F00  Asura_StringBuffer<64>::GetLength  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:201
//   0x013A2F10  Asura_StringBuffer<8>::GetLength  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:201
//   0x013A2F70  Asura_StringBuffer<16>::GetLength  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:201
//   0x013A0F60  Asura_StringBuffer<64>::GetMaxLength  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:215
//   0x013A11D0  Asura_StringBuffer<256>::GetMaxLength  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:215
//   0x013A0FA0  Asura_StringBuffer<64>::GetHash  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:226
//   0x013A1000  Asura_StringBuffer<64>::GetHash_IgnoreExtension  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:237
//   0x013A1060  Asura_StringBuffer<64>::IsBlank  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:248
//   0x013A1D10  Asura_StringBuffer<16>::MakeBlank  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:259
//   0x013A10B0  Asura_StringBuffer<64>::operator[]  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:270
//   0x013A1B20  Asura_StringBuffer<8>::operator[]  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:270
//   0x013A2DE0  Asura_StringBuffer<256>::operator[]  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:270
//   0x013A1210  Asura_StringBuffer<256>::operator[]  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:282
//   0x013A1BD0  Asura_StringBuffer<8>::operator=  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:295
//   0x013A1D50  Asura_StringBuffer<16>::operator=  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:295
//   0x013A1C40  Asura_StringBuffer<8>::operator+=  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:309
//   0x013A1EF0  Asura_StringBuffer<16>::operator+=  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:309
//   0x013A1E60  Asura_StringBuffer<16>::operator+=  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:324
//   0x013A1DC0  Asura_StringBuffer<16>::operator+=  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:354
//   0x013A12D0  Asura_StringBuffer<256>::CompareIgnoringExtension  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:371
//   0x013A1410  Asura_StringBuffer<256>::EqualsIgnoringExtension  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:409
//   0x013A1480  Asura_StringBuffer<256>::LessThanIgnoringExtension  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:423
//   0x013A14F0  Asura_StringBuffer<256>::GreaterThanIgnoringExtension  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:437
//   0x013A2890  Asura_StringBuffer<2048>::Compare  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:448
//   0x013A2FD0  Asura_StringBuffer<16>::Compare  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:448
//   0x013A15D0  Asura_StringBuffer<256>::operator>  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:486
//   0x013A1560  Asura_StringBuffer<256>::operator<  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:497
//   0x013A1640  Asura_StringBuffer<256>::operator==  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:508
//   0x013A1F80  Asura_StringBuffer<16>::operator==  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:508
//   0x013A16B0  Asura_StringBuffer<256>::operator!=  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:519
//   0x013A2970  Asura_StringBuffer<2048>::StartsWith  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:530
//   0x013A29E0  Asura_StringBuffer<2048>::EndsWith  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:541
//   0x013A2A50  Asura_StringBuffer<2048>::Contains  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:552
//   0x013A2AB0  Asura_StringBuffer<2048>::MakeLowercase  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:563
//   0x013A2B10  Asura_StringBuffer<2048>::MakeUppercase  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:574
//   0x013A1710  Asura_StringBuffer<256>::SplitFilename  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:585
//   0x013A1A60  Asura_StringBuffer<256>::Truncate  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:666
//   0x013A1FF0  Asura_StringBuffer<16>::StripWhitespace  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:678
//   0x013A2170  Asura_StringBuffer<16>::Copy  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:712
//   0x013A21D0  Asura_StringBuffer<16>::NCopy  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:723
//   0x013A2320  Asura_StringBuffer<16>::Cat  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:737
//   0x013A2280  Asura_StringBuffer<16>::Cat  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:748
//   0x013A2380  Asura_StringBuffer<16>::GetBoolValue  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:762
//   0x013A23E0  Asura_StringBuffer<16>::GetFloatValue  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:772
//   0x013A2440  Asura_StringBuffer<16>::GetIntValue  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:783
//   0x013A24B0  Asura_StringBuffer<16>::FindChar  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:794
//   0x013A2540  Asura_StringBuffer<16>::ReverseFindChar  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:816
//   0x013A30B0  Asura_StringBuffer<16>::VPrint  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:839
//   0x013A25F0  Asura_StringBuffer<16>::Print  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:851
//   0x013A26A0  Asura_StringBuffer<16>::CatPrint  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:866
//   0x013A2B70  operator<<<256>  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:884
//   0x013A2CB0  operator>><256>  c:\sourcecode\asura_root\asura\independent\core\asura_stringbuffer.h:908
//   0x013A2EA0  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x013A31B0  Asura_StringUtilGeneralTestsTest::`scalar deleting destructor'  (no line entries)
//   0x013A3220  Asura_StringUtilGeneralTestsTest::~Asura_StringUtilGeneralTestsTest  (no line entries)
//   0x013A3300  StringGeneralTestsTest::`scalar deleting destructor'  (no line entries)
//   0x013A3370  StringGeneralTestsTest::~StringGeneralTestsTest  (no line entries)
//   0x013A3450  StringBufferGeneralTestsTest::`scalar deleting destructor'  (no line entries)
//   0x013A34C0  StringBufferGeneralTestsTest::~StringBufferGeneralTestsTest  (no line entries)
//   0x0190AA30  `dynamic atexit destructor for 'Asura_StringUtilGeneralTestsInstance''  (no line entries)
//   0x0190AA80  `dynamic atexit destructor for 'StringGeneralTestsInstance''  (no line entries)
//   0x0190AAD0  `dynamic atexit destructor for 'StringBufferGeneralTestsInstance''  (no line entries)
