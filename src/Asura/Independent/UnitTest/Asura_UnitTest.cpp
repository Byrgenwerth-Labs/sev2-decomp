#include "Asura_UnitTest.h"
#include "Debugging/Asura_Logfile.h"
#include <stdio.h>
#include <string.h>








































// match: 0x01233F10
Asura_UnitTest_Failure::Asura_UnitTest_Failure(const Asura_String &xTestName, const Asura_String &xFileName,
    int iLineNumber, const Asura_String &xCondition)
    : m_xMessage(xCondition), m_xTestName(xTestName), m_xFileName(xFileName), m_iLineNumber(iLineNumber)
{
}




// match: 0x01233FA0
Asura_UnitTest_Failure::Asura_UnitTest_Failure(const Asura_String &xTestName, const Asura_String &xFileName,
    int iLineNumber, const Asura_String &xExpected, const Asura_String &xActual)
    : m_xTestName(xTestName),
      m_xFileName(xFileName),
      m_iLineNumber(iLineNumber)
{
    const char *szPart1 = "expected ";
    const char *szPart3 = " but was: ";

    char *acBuffer = new char[strlen(szPart1)
        + xExpected.GetLength()
        + strlen(szPart3)
        + xActual.GetLength()
        + 1];

    sprintf(acBuffer, "%s%s%s%s",
        szPart1,
        xExpected.GetString(),
        szPart3,
        xActual.GetString());

    m_xMessage = Asura_String(acBuffer);

    delete[] acBuffer;
}







// match: 0x01234140
Asura_UnitTest_TestResult::Asura_UnitTest_TestResult()
    : m_iFailureCount(0)
{
}

// match: 0x01234190
void Asura_UnitTest_TestResult::TestsStarted()
{


    __Asura_OutputToDebugger("Started running unit tests.\n");

}

// match: 0x012341F0
void Asura_UnitTest_TestResult::AddFailure(const Asura_UnitTest_Failure &xFailure)
{


    __Asura_OutputToDebugger("%s%s%s%s%s%s%ld%s%s\n",
        "Failure in test ",
        xFailure.m_xTestName.GetString(),
        ": \"",
        xFailure.m_xMessage.GetString(),
        "\" ",
        "line ",
        xFailure.m_iLineNumber,
        " in ",
        xFailure.m_xFileName.GetString());

    ++m_iFailureCount;
}


// match: 0x012342B0
void Asura_UnitTest_TestResult::TestsEnded(unsigned int uNumTestsRun)
{



    __Asura_OutputToDebugger("Finished running %u unit tests.\n", uNumTestsRun);
    if (m_iFailureCount > 0) {

        for (unsigned int u = 8; u--; ) { __Asura_OutputToDebugger("********************************\n"); }
        __Asura_OutputToDebugger("There were %d unit test failures\n", m_iFailureCount);
        for (unsigned int u = 8; u--; ) { __Asura_OutputToDebugger("********************************\n"); }

    } else {

        __Asura_OutputToDebugger("There were no test failures\n");
    }

}


























// match: 0x012343C0
void Asura_UnitTest_TestRegistry::AddTest(Asura_UnitTest_Test *pxTest)
{
    GetInstance().Add(pxTest);
}

// match: 0x01234420
void Asura_UnitTest_TestRegistry::RunAllTests(Asura_UnitTest_TestResult &xResult)
{

    GetInstance().Run(xResult);
}

// match: 0x01234480
Asura_UnitTest_TestRegistry &Asura_UnitTest_TestRegistry::GetInstance()
{
    static Asura_UnitTest_TestRegistry ls_Registry;
    return ls_Registry;
}

// match: 0x012344C0
void Asura_UnitTest_TestRegistry::Add(Asura_UnitTest_Test *pxTest)
{
    if (!m_pxTests) {

        m_pxTests = pxTest;
    } else {


        pxTest->SetNext(m_pxTests);
        m_pxTests = pxTest;
    }
}
// match: 0x01234540
void Asura_UnitTest_TestRegistry::Run(Asura_UnitTest_TestResult &xResult)
{
    unsigned int uNumTests = 0;
    xResult.TestsStarted();

    for (Asura_UnitTest_Test *pxTest = m_pxTests; pxTest; pxTest = pxTest->GetNext()) {


        pxTest->Run(xResult);
        ++uNumTests;
    }

    xResult.TestsEnded(uNumTests);
}








// match: 0x01234670
Asura_UnitTest_Test::Asura_UnitTest_Test(const Asura_String &xTestName)
    : m_xName(xTestName)
{
    Asura_UnitTest_TestRegistry::AddTest(this);
}

// match: 0x012346F0
Asura_UnitTest_Test *Asura_UnitTest_Test::GetNext() const
{
    return m_pxNext;
}

// match: 0x01234730
void Asura_UnitTest_Test::SetNext(Asura_UnitTest_Test *pxTest)
{
    m_pxNext = pxTest;
}


// match: 0x01234780
void Asura_UnitTest_RunAllTests()
{


    evilg_Asura_UnitTest_64Bit = true;

    evilg_Asura_UnitTest_BitPacker = true;

    evilg_Asura_UnitTest_ChunkSystem = true;

    evilg_Asura_UnitTest_FixedArray = true;

    evilg_Asura_UnitTest_HeapArray = true;

    evilg_Asura_UnitTest_ListsPoolsEtc = true;

    evilg_Asura_UnitTest_Maths = true;

    evilg_Asura_UnitTest_Maths_SoA = true;

    evilg_Asura_UnitTest_Maths_Trig = true;

    evilg_Asura_UnitTest_Maths_Vector3 = true;

    evilg_Asura_UnitTest_Maths_Vector4 = true;

    evilg_Asura_UnitTest_Memheap = true;

    evilg_Asura_UnitTest_Multithread = true;

    evilg_Asura_UnitTest_Physics_Ragdoll = true;

    evilg_Asura_UnitTest_String = true;


    Asura_UnitTest_TestResult xTestResult;
    Asura_UnitTest_TestRegistry::RunAllTests(xTestResult);
}

// match: 0x012348A0
void Asura_UnitTest_RunAllTests(Asura_UnitTest_TestResult &xResult)
{
    Asura_UnitTest_TestRegistry::RunAllTests(xResult);
}

// match: 0x012348F0
Asura_String StringFrom(bool bValue)
{
    char acBuffer[6];
    Asura_PrintfToBfr(acBuffer, "%s", sizeof(acBuffer), true, bValue ? "true" : "false");
    return Asura_String(acBuffer);
}
// match: 0x012349E0
Asura_String StringFrom(const char *szValue)
{
    return Asura_String(szValue);
}
// match: 0x01234A40
Asura_String StringFrom(int iValue)
{
    char acBuffer[20];
    Asura_PrintfToBfr(acBuffer, "%d", sizeof(acBuffer), true, iValue);
    return Asura_String(acBuffer);
}
// match: 0x01234B10
Asura_String StringFrom(unsigned int uValue)
{
    char acBuffer[20];
    Asura_PrintfToBfr(acBuffer, "%u", sizeof(acBuffer), true, uValue);
    return Asura_String(acBuffer);
}
// match: 0x01234BE0
Asura_String HexStringFrom(unsigned int uValue)
{
    char acBuffer[20];
    Asura_PrintfToBfr(acBuffer, "0x%08X", sizeof(acBuffer), true, uValue);
    return Asura_String(acBuffer);
}
// match: 0x01234CB0
Asura_String StringFrom(float fValue)
{
    union {
        float m_fValue;
        unsigned int m_uValue;
    } xTemp;


    xTemp.m_fValue = fValue;

    char acBuffer[40];

    Asura_PrintfToBfr(acBuffer, "%f [0x%08x]", sizeof(acBuffer), true,
        Asura_Maths::FtoD(fValue), xTemp.m_uValue);
    return Asura_String(acBuffer);
}
// match: 0x01234DB0
Asura_String StringFrom(const Asura_String &xValue)
{
    return xValue;
}
// match: 0x01234E10
Asura_String StringFrom(const Asura_Vector_3 &xValue)
{
    char acBuffer[60];
    Asura_PrintfToBfr(acBuffer, "{%f,%f,%f}", sizeof(acBuffer), true, Asura_Maths::FtoD(xValue.x), Asura_Maths::FtoD(xValue.y), Asura_Maths::FtoD(xValue.z));
    return Asura_String(acBuffer);
}
// match: 0x01234F20
Asura_String StringFrom(const Asura_IntVector_2 &xValue)
{
    char acBuffer[40];
    Asura_PrintfToBfr(acBuffer, "{%d,%d}", 20, true, xValue.iX, xValue.iY);
    return Asura_String(acBuffer);
}
