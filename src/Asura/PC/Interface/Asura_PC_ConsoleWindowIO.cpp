#include "Interface/Asura_PC_ConsoleWindowIO.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Time_System.h"
#include "Debugging/Asura_Logfile.h"
#include "Debugging/Asura_Version.h"

// data: 0x01E61080
bool Asura_PC_ConsoleWindowIO::s_bQuitRequested = false;

// data: 0x01A310E4
const char *DEDICATED_LOGFILE = "logfiles\\dedicated_console.txt";


















// match: 0x013F5C30
BOOL WINAPI ConsoleHandlerRoutine(DWORD dwCtrlType)
{
    switch (dwCtrlType) {
    case CTRL_C_EVENT:
        return TRUE;
    case CTRL_BREAK_EVENT:
    case CTRL_CLOSE_EVENT:
    case CTRL_LOGOFF_EVENT:
    case CTRL_SHUTDOWN_EVENT:
        Asura_PC_ConsoleWindowIO::RequestQuit();
        return TRUE;
    default:
        return FALSE;
    }
}





// match: 0x013F5D20
void ConsolePrintf(int x, int y, unsigned int uColour, const char *szFormat, ...)
{
    char *str = new char[256];
    va_list xArgs;
    va_start(xArgs, szFormat);
    Asura_PrintfToBfr(str, szFormat, xArgs, 256, true);
    va_end(xArgs);

    unsigned long uIgnore;
    COORD coord;
    coord.X = static_cast<short>(x);
    coord.Y = static_cast<short>(y);
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), str, strlen(str + 1), &uIgnore, NULL);
    delete[] str;
}













// match: 0x013F5ED0
// Asura_PC_ConsoleWindowIO::Asura_PC_ConsoleWindowIO
Asura_PC_ConsoleWindowIO::Asura_PC_ConsoleWindowIO(const char *szGameName)
{
    FreeConsole();
    AllocConsole();

    COORD xCoord = GetLargestConsoleWindowSize(GetStdHandle(STD_OUTPUT_HANDLE));
    SetConsoleScreenBufferSize(GetStdHandle(STD_OUTPUT_HANDLE), xCoord);
    SetConsoleCtrlHandler(ConsoleHandlerRoutine, TRUE);

    SMALL_RECT xConsoleWindowRect;
    xConsoleWindowRect.Left = 0;
    xConsoleWindowRect.Top = 0;
    xConsoleWindowRect.Right = 80;
    xConsoleWindowRect.Bottom = 19;
    SetConsoleWindowInfo(GetStdHandle(STD_OUTPUT_HANDLE), TRUE, &xConsoleWindowRect);

    m_hStdIn = GetStdHandle(STD_INPUT_HANDLE);
    m_hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (m_hStdIn == INVALID_HANDLE_VALUE && m_hStdOut == INVALID_HANDLE_VALUE) {
        ASURA_ASSERT(false, "");
        return;
    }

    char acTitle[64];
    Asura_PrintfToBfr(acTitle, "%s : %s", 64, true, szGameName, Asura_BuildTimeAndDate);
    SetConsoleTitleA(acTitle);
    m_wszCachedInputBfr[0] = L'\0';
    m_xOutputCursorPos.X = 0;
    m_xOutputCursorPos.Y = 0;
    m_bCtrlC = false;
    ClearOutput();
}

// match: 0x013F6430
// Asura_PC_ConsoleWindowIO::~Asura_PC_ConsoleWindowIO
Asura_PC_ConsoleWindowIO::~Asura_PC_ConsoleWindowIO()
{
    if (m_hStdIn != INVALID_HANDLE_VALUE) {
        CloseHandle(m_hStdIn);
    }
    if (m_hStdOut != INVALID_HANDLE_VALUE) {
        CloseHandle(m_hStdOut);
    }
    FreeConsole();
}

// match: 0x013F64F0
// Asura_PC_ConsoleWindowIO::AddOutput
void Asura_PC_ConsoleWindowIO::AddOutput(const wchar_t *wszData)
{
    ClearInputBfrDisplay();
    AddOutputInternal(wszData, true, true);

    unsigned int uCurFrame = Asura_Timers::GetFrameNumber();
    static unsigned int ls_uLastFrame = 0;
    if (ls_uLastFrame != uCurFrame) {
        ls_uLastFrame = uCurFrame;
        static wchar_t ls_awcLastDateAndTime[128] = L"";
        const wchar_t *wszDateAndTime = Asura_Time_System::GetCurrentDateAndTimeString(ASURA_DATE_MINIMAL);
        if (wcscmp(wszDateAndTime, ls_awcLastDateAndTime) != 0) {
            Asura_PrintfToBfr(ls_awcLastDateAndTime, L"%s", 128, true, wszDateAndTime);
            __Asura_LogfileOutput(DEDICATED_LOGFILE, "\nframe %u: %S\n", uCurFrame, wszDateAndTime);
        } else {
            __Asura_LogfileOutput(DEDICATED_LOGFILE, "\nframe %u\n", uCurFrame);
        }
    }
    __Asura_LogfileOutput(DEDICATED_LOGFILE, "  %S\n", wszData);
    RefreshInputBfrDisplay(false, false);
}

// match: 0x013F6650
// Asura_PC_ConsoleWindowIO::AddOutputInternal
void Asura_PC_ConsoleWindowIO::AddOutputInternal(const wchar_t *wszOutput, bool bAppendNewline, bool bUpdateCursorPos)
{
    if (m_hStdOut == INVALID_HANDLE_VALUE || wszOutput == NULL || *wszOutput == L'\0') {
        return;
    }
    unsigned long uIgnore;
    WriteConsoleW(m_hStdOut, wszOutput, wcslen(wszOutput), &uIgnore, NULL);
    if (bAppendNewline) {
        WriteConsoleW(m_hStdOut, L"\n", 1, &uIgnore, NULL);
    }
    if (bUpdateCursorPos) {
        CONSOLE_SCREEN_BUFFER_INFO xBfrInfo;
        GetConsoleScreenBufferInfo(m_hStdOut, &xBfrInfo);
        m_xOutputCursorPos = xBfrInfo.dwCursorPosition;
    }
}

// match: 0x013F67D0
// Asura_PC_ConsoleWindowIO::ClearInputBfrDisplay
void Asura_PC_ConsoleWindowIO::ClearInputBfrDisplay()
{
    if (m_hStdIn == INVALID_HANDLE_VALUE || m_hStdOut == INVALID_HANDLE_VALUE) {
        return;
    }

    if (m_wszCachedInputBfr[0] != L'\0') {
        COORD xPos;
        xPos.X = 0;
        xPos.Y = m_xOutputCursorPos.Y;
        SetConsoleCursorPosition(m_hStdOut, xPos);

        wchar_t wszInputBfrOverwrite[128];
        for (unsigned int u = 0; u < 2; ++u) {
            const wchar_t *wszIn = (u != 0) ? m_wszCachedInputBfr : L"> ";
            wchar_t *wszOut = wszInputBfrOverwrite;
            do {
                *wszOut++ = (*wszIn != L'\0' && *wszIn != L'\n') ? L' ' : *wszIn;
            } while (*wszIn++);
            AddOutputInternal(wszInputBfrOverwrite, false, false);
        }
    }
    SetConsoleCursorPosition(m_hStdOut, m_xOutputCursorPos);
}

// match: 0x013F6A60
// Asura_PC_ConsoleWindowIO::ClearOutput
void Asura_PC_ConsoleWindowIO::ClearOutput()
{
    ClearInputBfrDisplay();

    CONSOLE_SCREEN_BUFFER_INFO xScrBfrInfo;
    GetConsoleScreenBufferInfo(m_hStdOut, &xScrBfrInfo);
    m_xOutputCursorPos.X = 0;
    m_xOutputCursorPos.Y = 0;

    unsigned int uNumChars = xScrBfrInfo.dwSize.X * xScrBfrInfo.dwSize.Y;
    unsigned long uWritten;
    FillConsoleOutputCharacterA(m_hStdOut, ' ', uNumChars, m_xOutputCursorPos, &uWritten);
    RefreshInputBfrDisplay(false, false);
}

// match: 0x013F6BA0
// Asura_PC_ConsoleWindowIO::GetInput
void Asura_PC_ConsoleWindowIO::GetInput(void (__cdecl *pfnInputCallback)(wchar_t))
{
    if (m_hStdIn == INVALID_HANDLE_VALUE) {
        return;
    }

    unsigned long uNumInputEvents = 0;
    if (!GetNumberOfConsoleInputEvents(m_hStdIn, &uNumInputEvents) || uNumInputEvents == 0) {
        return;
    }

    bool bAnyInput = false;
    INPUT_RECORD xNextInputRecord;
    for (unsigned long uEvent = 0; uEvent < uNumInputEvents; ++uEvent) {
        unsigned long uNumInputEventsRead;
        if (!ReadConsoleInputW(m_hStdIn, &xNextInputRecord, 1, &uNumInputEventsRead) || uNumInputEventsRead != 1) {
            break;
        }
        if (xNextInputRecord.EventType == MOUSE_EVENT) {
            continue;
        }
        if (xNextInputRecord.EventType != KEY_EVENT) {
            continue;
        }

        const KEY_EVENT_RECORD &xKeyEventRecord = xNextInputRecord.Event.KeyEvent;
        if (!xKeyEventRecord.bKeyDown) {
            continue;
        }

        const unsigned int uVK = xKeyEventRecord.wVirtualKeyCode;
        wchar_t wcKey = L'\0';
        switch (uVK) {
        case VK_BACK:
            wcKey = 8;
            break;
        case VK_DELETE:
            wcKey = 0xe00a;
            break;
        case VK_DOWN:
            wcKey = 0xe008;
            break;
        case VK_END:
            wcKey = 0xe003;
            break;
        case VK_ESCAPE:
            wcKey = 27;
            break;
        case VK_HOME:
            wcKey = 0xe004;
            break;
        case VK_LEFT:
            wcKey = 0xe005;
            break;
        case VK_RETURN:
            wcKey = 13;
            break;
        case VK_RIGHT:
            wcKey = 0xe007;
            break;
        case VK_TAB:
            wcKey = 9;
            break;
        case VK_UP:
            wcKey = 0xe006;
            break;
        default: {
            const wchar_t wcIn = xKeyEventRecord.uChar.UnicodeChar;
            if (iswgraph(wcIn) || wcIn == L' ') {
                wcKey = wcIn;
            } else if (wcIn == 3) {
                m_bCtrlC = true;
            }
            break;
        }
        }

        if (wcKey != L'\0') {
            unsigned int u = xKeyEventRecord.wRepeatCount;
            while (u--) {
                pfnInputCallback(wcKey);
            }
            bAnyInput = true;
        }
    }

    if (bAnyInput) {
        RefreshInputBfrDisplay(true, true);
    }
}

// match: 0x013F6FE0
// Asura_PC_ConsoleWindowIO::RefreshInputBfrDisplay
void Asura_PC_ConsoleWindowIO::RefreshInputBfrDisplay(bool bCheckIfReqd, bool bNeedToClearFirst)
{
    const wchar_t *wszCurInput;
    unsigned int uCurCursorPos;
    Asura_CommandConsole::GetInputBfrInfo(&wszCurInput, &uCurCursorPos);

    if (!bCheckIfReqd || wcscmp(wszCurInput, m_wszCachedInputBfr) != 0) {
        if (bNeedToClearFirst) {
            ClearInputBfrDisplay();
        }
        wcscpy(m_wszCachedInputBfr, wszCurInput);
        SetConsoleCursorPosition(m_hStdOut, m_xOutputCursorPos);
        AddOutputInternal(L"> ", false, false);
        AddOutputInternal(m_wszCachedInputBfr, false, false);
    }

    if (!bCheckIfReqd || uCurCursorPos != m_uCachedCursorPos) {
        m_uCachedCursorPos = uCurCursorPos;
        COORD xPos;
        xPos.X = static_cast<short>(wcslen(L"> ") + m_uCachedCursorPos);
        xPos.Y = m_xOutputCursorPos.Y;
        SetConsoleCursorPosition(m_hStdOut, xPos);
    }
}

// match: 0x013F7200
// Asura_PC_ConsoleWindowIO::Render
void Asura_PC_ConsoleWindowIO::Render()
{
    RefreshInputBfrDisplay(true, true);
}

// match: 0x013F7260
// Asura_PC_ConsoleWindowIO::Reset
void Asura_PC_ConsoleWindowIO::Reset()
{
}

// match: 0x013F72A0
// Asura_PC_ConsoleWindowIO::Update
void Asura_PC_ConsoleWindowIO::Update()
{
    if (m_bCtrlC) {
        Asura_CommandConsole::Execute(L"quit");
    }
}

// match: 0x013F7310
// Asura_PC_ConsoleWindowIO::GetLineSplitPoint
const wchar_t *Asura_PC_ConsoleWindowIO::GetLineSplitPoint(const wchar_t *wszLine)
{
    return wszLine + wcslen(wszLine);
}

// match: 0x013F7380
// Asura_PC_ConsoleWindowIO::Printf
int __cdecl Asura_PC_ConsoleWindowIO::Printf(int x, int y, const char *szformat, ...)
{
    va_list arg;
    va_start(arg, szformat);
    int ret = PrintArgs(x, y, szformat, arg);
    va_end(arg);
    return ret;
}

// match: 0x013F7440
// Asura_PC_ConsoleWindowIO::PrintArgs
int Asura_PC_ConsoleWindowIO::PrintArgs(int x, int y, const char *szformat, char *&args)
{
    char bfr[128];
    Asura_PrintfToBfr(bfr, szformat, args, 128, true);
    return PrintStr(x, y, bfr);
}





// match: 0x013F7530
// Asura_PC_ConsoleWindowIO::PrintStr
int Asura_PC_ConsoleWindowIO::PrintStr(int x, int y, const char *szstring)
{
    ASURA_ASSERT(false, "TO DO : Implement me.");
    return y;
}
