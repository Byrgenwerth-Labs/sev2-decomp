#include "Debugging/Asura_Assert.h"
#include "Debugging/Asura_Logfile.h"
#include "Debugging/Asura_DebugText.h"
#include "Rendering/Asura_Viewport.h"
#include "Core/Asura_Atomic.h"
#include "Core/Asura_Multithread.h"

// data: 0x0193F534
static const unsigned int uMAX_ERROR_LINE_LENGTH = 128;

// data: 0x01A2D235
unsigned char g_ucAssertIgnoreCounter = 1;
// data: 0x01A2D236
static bool s_bFirstTimeAssertFired = true;
// data: 0x01B9AB04
static bool g_bIgnoreAllAsserts = false;
// data: 0x01B9AB08
static unsigned int g_uNumAssertsWhilstIgnoreAll = 0;


































// match: 0x00D507C0
void AsuraAssert_LogClearLog()
{
    if (s_bFirstTimeAssertFired)
    {
        s_bFirstTimeAssertFired = false;
    }
}



































// match: 0x00D50810
// stop: CRC relocation CRC 0x8AC3C2EA vs 0x830FFDEB (data CRC 0xA033CAA7 and all 135 instructions/referents match; likely ucIgnore scope number from logfile macros)
void AsuraAssert_SetIgnoreAll(bool bIgnore)
{
    if (bIgnore != g_bIgnoreAllAsserts)
    {
        AsuraAssert_LogClearLog();

        if (bIgnore)
        {
            __Asura_LogfileOutput(Asura_Platform_Assert_GetLogFileName(), "****************************************************************\n");
            __Asura_LogfileOutput(Asura_Platform_Assert_GetLogFileName(), "*** About to prevent all subsequent asserts from appearing...***\n");
            __Asura_LogfileOutput(Asura_Platform_Assert_GetLogFileName(), "****************************************************************\n");
            __Asura_LogfileOutput(Asura_Platform_Assert_GetLogFileName(), "\n\n");

            __Asura_OutputToDebugger("\n\n");
            __Asura_OutputToDebugger("****************************************************************\n");
            __Asura_OutputToDebugger("*** About to prevent all subsequent asserts from appearing...***\n");
            __Asura_OutputToDebugger("****************************************************************\n");
            __Asura_OutputToDebugger("* \\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\ \n");
            __Asura_OutputToDebugger("*  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\\n\n");
        }
        else
        {
            __Asura_LogfileOutput(Asura_Platform_Assert_GetLogFileName(), "****************************************************************\n");
            __Asura_LogfileOutput(Asura_Platform_Assert_GetLogFileName(), "*** ...re-enabling asserts.                                  ***\n");
            __Asura_LogfileOutput(Asura_Platform_Assert_GetLogFileName(), "****************************************************************\n");
            __Asura_LogfileOutput(Asura_Platform_Assert_GetLogFileName(), "\n\n");

            __Asura_OutputToDebugger("* \\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\  /\\ \n");
            __Asura_OutputToDebugger("*   \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\/  \\\n");
            __Asura_OutputToDebugger("****************************************************************\n");
            __Asura_OutputToDebugger("*** ...re-enabling asserts.                                  ***\n");
            __Asura_OutputToDebugger("****************************************************************\n\n");
        }

        g_bIgnoreAllAsserts = bIgnore;
        ASURA_ASSERTF((bIgnore || (g_uNumAssertsWhilstIgnoreAll == 0)), "%d asserts fired whilst disabled - see log-file for further details.", g_uNumAssertsWhilstIgnoreAll);
        g_uNumAssertsWhilstIgnoreAll = 0;
    }
}


// match: 0x00D50AA0
bool AsuraAssert_GetIgnoreAll()
{
    return g_bIgnoreAllAsserts;
}

// match: 0x00D50AE0
void AsuraAssert_ReEnableAll()
{
    do
    {
        g_ucAssertIgnoreCounter++;
    } while (g_ucAssertIgnoreCounter == 0);
}

// match: 0x00D50B30
bool AsuraAssert_ConsoleCmd_EnableAsserts(bool bHelp)
{
    if (bHelp)
    {
        return true;
    }

    AsuraAssert_SetIgnoreAll(false);
    AsuraAssert_ReEnableAll();
    return true;
}

// match: 0x00D50BA0
void AsuraAssert_RecordAssertHitWhileIgnoringAll()
{
    g_uNumAssertsWhilstIgnoreAll++;
}

// match: 0x00D510C0
static void Asura_DebugTextAssert_RenderButton(unsigned int uButtonID, unsigned int uCurrentSelection, unsigned int &uCursorButton, unsigned int uButtonX, unsigned int uButtonY, const char *szTextOn, const char *szTextOff)
{
    int iFlags = 0;
    const bool bSelected = (uButtonID == uCurrentSelection);
    const unsigned int uColour = bSelected ? 0xFFFFFFFF : 0xFFAAAAAA;
    Asura_DebugText::AddTextBlock(uButtonX, uButtonY + 2, uColour, iFlags, bSelected ? szTextOn : szTextOff);
}

// match: 0x00D50BE0
unsigned int AsuraAssert_RenderDebugTextAssert(const char *szTitleString, const char *szErrorString, const unsigned int uSelectedButton)
{
    unsigned int uCursorButton = 999;

    char aszErrorText[16][128];
    Asura_Mem::Set(aszErrorText, 0, sizeof(aszErrorText));

    int iFlags = 0;
    unsigned int uCharPos = 0;
    unsigned int uLine = 0;
    unsigned int uLinePos = 0;

    const unsigned int uViewportW = Asura_Viewport::GetWidth();
    const unsigned int uSpacingToButtons = 2;
    const unsigned int uTextOffsetX = (uViewportW > 480) ? 4 : 2;
    const unsigned int uMaxCharsWide = uViewportW / 10;
    const unsigned int uMaxMenuStringLength = uTextOffsetX + 24;
    const unsigned int uMaxErrorWidth = Asura_Maths::Min<unsigned int>(uMaxCharsWide - uMaxMenuStringLength, uMAX_ERROR_LINE_LENGTH);

    while (uLine < 16 && szErrorString[uCharPos] != '\0')
    {
        uLinePos = 0;
        while (uLinePos < uMaxErrorWidth && szErrorString[uCharPos] != '\0')
        {
            if (szErrorString[uCharPos] == '\n')
            {
                if (uLinePos == 0)
                {
                    aszErrorText[uLine][uLinePos] = ' ';
                }
                uCharPos++;
                break;
            }
            else
            {
                aszErrorText[uLine][uLinePos] = szErrorString[uCharPos];
                uLinePos++;
                uCharPos++;
            }
        }
        uLine++;
    }

    const unsigned int uTextOffsetY = 5;
    const unsigned int uTitlePosX = 0;
    const unsigned int uTitlePosY = 0;
    const unsigned int uErrorPosX = 0;
    const unsigned int uErrorPosY = 4;

    const unsigned int uButtonPosX = uMaxErrorWidth + uTextOffsetX + uSpacingToButtons;
    unsigned int uButtonPosY = 3;

    Asura_DebugText::AddTextBlock(uTitlePosX + 2, uTitlePosY + uTextOffsetY, 0xFFFFFFFF, iFlags, szTitleString);
    Asura_DebugText::AddTextBlock(uTitlePosX + 2, uTitlePosY + uTextOffsetY + 1, 0xFFFFFFFF, iFlags, "_______________________");

    for (unsigned int u = 0; u < 16; u++)
    {
        if (aszErrorText[u][0] == '\0')
        {
            break;
        }
        Asura_DebugText::AddTextBlock(uErrorPosX + 2, uErrorPosY + uTextOffsetY + u, 0xFFDDDDDD, iFlags, aszErrorText[u]);
    }

    Asura_DebugTextAssert_RenderButton(0, uSelectedButton, uCursorButton, uButtonPosX, uButtonPosY, ">>  Ignore (once)  <<", "    Ignore (once)");
    uButtonPosY += 5;
    Asura_DebugTextAssert_RenderButton(1, uSelectedButton, uCursorButton, uButtonPosX, uButtonPosY, ">> Ignore (always) <<", "   Ignore (always)");
    uButtonPosY += 5;
    Asura_DebugTextAssert_RenderButton(2, uSelectedButton, uCursorButton, uButtonPosX, uButtonPosY, ">>      Break      <<", "        Break");

    return uCursorButton;
}

// match: 0x00D51180
void AsuraAssert_CheckForInitialise()
{
    static volatile unsigned int s_uAssertInitCounter = 0;
    static volatile unsigned int s_uAssertFullyInitialised = 0;

    if (!s_uAssertFullyInitialised)
    {
        if (Asura_Atomic::Increment(s_uAssertInitCounter) == 1)
        {
            AsuraAssert_PlatformInitialise();
            Asura_Atomic::Increment(s_uAssertFullyInitialised);
        }
        else
        {
            while (!s_uAssertFullyInitialised)
            {
                Asura_Thread_System::YieldCurrentThread();
            }
        }
    }
}
