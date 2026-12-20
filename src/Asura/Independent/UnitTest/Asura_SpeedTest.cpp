#include "UnitTest/Asura_SpeedTest.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Logfile.h"
























































// match: 0x01221360
void Asura_SpeedTest_TestRegistry::AddTest(Asura_SpeedTest_Test *pxTest)
{
    GetInstance().Add(pxTest);
}

// match: 0x012213C0
void Asura_SpeedTest_TestRegistry::RunAllTests()
{
    GetInstance().Run();
}

// match: 0x01221410
Asura_SpeedTest_TestRegistry &Asura_SpeedTest_TestRegistry::GetInstance()
{
    static Asura_SpeedTest_TestRegistry ls_Registry;
    return ls_Registry;
}

// match: 0x01221450
void Asura_SpeedTest_TestRegistry::Add(Asura_SpeedTest_Test *pxTest)
{
    if (!m_pxTests)
    {
        m_pxTests = pxTest;
    }
    else
    {
        pxTest->SetNext(m_pxTests);
        m_pxTests = pxTest;
    }
}
// match: 0x012214D0
void Asura_SpeedTest_TestRegistry::Run()
{
    unsigned int uNumTests = 0;

    for (Asura_SpeedTest_Test *pxTest = m_pxTests; pxTest; pxTest = pxTest->GetNext())
    {
        if (!pxTest->IsDummy())
        {
            float fStart = Asura_Timers::GetTimeInFrame();
            pxTest->Run();

            ASURA_OUTPUT_TO_DEBUGGER("test %s took %.03f milliseconds\n", pxTest->GetName(), (Asura_Timers::GetTimeInFrame() - fStart) * 1000.0f);
            ++uNumTests;
        }
    }


    const void *pCurAddress = NULL;
    const Asura_SpeedTest_Test *pxTest = GetNextByAddress(pCurAddress);
    while (pxTest)
    {
        pCurAddress = pxTest->GetMarker();

        const Asura_SpeedTest_Test *pxNextTest = GetNextByAddress(pCurAddress);
        if (pxNextTest && !pxTest->IsDummy())
        {
            ASURA_OUTPUT_TO_DEBUGGER("test '%s' code size = %u bytes\n", pxTest->GetName(),
                static_cast<const char *>(pxNextTest->GetMarker()) -
                static_cast<const char *>(pCurAddress));
        }

        pxTest = pxNextTest;
    }
}
// match: 0x01221700
const Asura_SpeedTest_Test *Asura_SpeedTest_TestRegistry::GetNextByAddress(const void *pCurAddress)
{
    Asura_SpeedTest_Test *pxRet = NULL;
    const void *pLeastAddress = NULL;

    for (Asura_SpeedTest_Test *pxTest = m_pxTests; pxTest; pxTest = pxTest->GetNext())
    {
        const void *pAddress = pxTest->GetMarker();
        if (pAddress > pCurAddress && (!pLeastAddress || pAddress < pLeastAddress))
        {
            pLeastAddress = pAddress;
            pxRet = pxTest;
        }
    }

    return pxRet;
}







// match: 0x012217D0
Asura_SpeedTest_Test::Asura_SpeedTest_Test(const Asura_String &xTestName)
    : m_xName(xTestName)
{
    Asura_SpeedTest_TestRegistry::AddTest(this);
}

// match: 0x01221960
Asura_SpeedTest_Test *Asura_SpeedTest_Test::GetNext() const
{
    return m_pxNext;
}

// match: 0x012219A0
void Asura_SpeedTest_Test::SetNext(Asura_SpeedTest_Test *pxTest)
{
    m_pxNext = pxTest;
}


// match: 0x012219F0
void Asura_SpeedTest_RunAllTests()
{
    Asura_SpeedTest_TestRegistry::RunAllTests();
}
