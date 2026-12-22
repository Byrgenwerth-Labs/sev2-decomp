#include "Debugging/Asura_Assert.h"

#include "Core/Asura_CallStack.h"
#include "Core/Asura_Core.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Windows.h"
#include "Debugging/Asura_Logfile.h"
#include "Debugging/Asura_Version.h"
#include "resource.h"

// data: 0x019BD360
static const char ASSERTION_LOGFILE_TXT[260] = "logfiles\\Assert!.txt";

// data: 0x01E5F858
static char g_szOutputBuffer[2048];
// data: 0x01E60058
static unsigned char *g_pucAsuraAssertfIgnore = NULL;
// data: 0x01E6005C
static const char *g_szAsuraAssertfCondition = NULL;
// data: 0x01E60060
static int g_iAsuraAssertfLine = 0;
// data: 0x01E60064
static const char *g_szAsuraAssertfFile = NULL;
// data: 0x01E60068
static CRITICAL_SECTION g_xAssertCritSec;
// data: 0x01E60080
static bool g_bShuttingDown = false;

static void CopyAssertToClipboard(const char *szText);

class CriticalSectionHolder {
    CRITICAL_SECTION &m_xAssertCritSec;
public:
    CriticalSectionHolder(CRITICAL_SECTION &xAssertCritSec);
    ~CriticalSectionHolder();
};

class Asura_AssertDialog {
public:
    static int DoModal(const char *pszText);
private:
    Asura_AssertDialog(const char *pszText);
    static INT_PTR CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    void OnInitDialog(HWND hWnd);
    const char *m_pszText;
    void ClearDialog(HWND hWnd);
};









































// match: 0x013F0700
// CriticalSectionHolder::CriticalSectionHolder
CriticalSectionHolder::CriticalSectionHolder(CRITICAL_SECTION &xAssertCritSec)
    : m_xAssertCritSec(xAssertCritSec)
{
    EnterCriticalSection(&m_xAssertCritSec);
}
// match: 0x013F0770
CriticalSectionHolder::~CriticalSectionHolder() {
    LeaveCriticalSection(&m_xAssertCritSec);
}












// match: 0x013EF990
// Asura_AssertDialog::Asura_AssertDialog
Asura_AssertDialog::Asura_AssertDialog(const char *pszText)
{
    m_pszText = pszText;
}














// match: 0x013EF840
// Asura_AssertDialog::DoModal
int Asura_AssertDialog::DoModal(const char *pszText)
{
    Asura_AssertDialog xDialog(pszText);
    HINSTANCE hInstance = Asura_Windows::GetWindowhInstance();
    HWND hWnd = Asura_Core::IsMainThread() ? Asura_Windows::GetWindowHandle(0) : NULL;
    DLGPROC pxDlgProc = WindowProc;
    int iRet = DialogBoxParamA(hInstance, MAKEINTRESOURCEA(IDD_ASSERT), hWnd, pxDlgProc, reinterpret_cast<LPARAM>(&xDialog)); // RULE-EXCEPTION: R4, Win32 DialogBoxParamA LPARAM pointer round-trip
    return iRet;
}




























// match: 0x013EF9E0
// Asura_AssertDialog::WindowProc
INT_PTR CALLBACK Asura_AssertDialog::WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    Asura_AssertDialog *pxThis = reinterpret_cast<Asura_AssertDialog *>(GetWindowLongA(hWnd, GWL_USERDATA)); // RULE-EXCEPTION: R4, Win32 GWL_USERDATA pointer round-trip
    if (pxThis == NULL && uMsg != WM_INITDIALOG) {
        return FALSE;
    }

    switch (uMsg) {
    case WM_INITDIALOG:
        pxThis = reinterpret_cast<Asura_AssertDialog *>(lParam); // RULE-EXCEPTION: R4, Win32 WM_INITDIALOG LPARAM pointer round-trip
        SetWindowLongA(hWnd, GWL_USERDATA, lParam);
        pxThis->OnInitDialog(hWnd);
        return FALSE;

    case WM_DESTROY:
        return TRUE;

    case WM_COMMAND:
        {
            int iControlID = LOWORD(wParam);
            switch (iControlID) {
            case IDC_ASSERT_BREAK:
            case IDC_ASSERT_IGNORE:
            case IDC_ASSERT_IGNORE_ALL:
            case IDC_ASSERT_IGNORE_ALWAYS:
                pxThis->ClearDialog(hWnd);
                EndDialog(hWnd, iControlID);
                return TRUE;
            }
        }
        break;
    }

    return FALSE;
}


































// match: 0x013EFB80
// Asura_AssertDialog::OnInitDialog
void Asura_AssertDialog::OnInitDialog(HWND hWnd)
{
    bool bApplicationIsActive = Asura_Windows::IsApplicationActive();

    if (m_pszText != NULL) {
        char szText[8192];
        const char *pcFrom = m_pszText;
        char *pcTo = szText;
        unsigned int iPos = 0;

        while (iPos < 8189 && *pcFrom) {
            if (*pcFrom == '\n') {
                *pcTo++ = '\r';
                *pcTo++ = '\n';
                pcFrom++;
                iPos += 2;
            } else if (*pcFrom == '\r') {
                pcFrom++;
            } else {
                *pcTo++ = *pcFrom++;
                iPos++;
            }
        }
        *pcTo++ = '\0';

        HWND hWndControl = GetDlgItem(hWnd, IDC_ASSERT_TEXT);
        if (hWndControl != NULL) {
            SetWindowTextA(hWndControl, szText);
        }
    }

    HWND hWndControl = GetDlgItem(hWnd, IDC_ASSERT_IGNORE_ALWAYS);
    if (hWndControl != NULL) {
        SetFocus(hWndControl);
    }

    hWndControl = GetDlgItem(hWnd, IDC_ASSERT_IGNORE_ALL);
    if (hWndControl != NULL) {
        EnableWindow(hWndControl, FALSE);
        ShowWindow(hWndControl, SW_HIDE);
    }

    hWndControl = GetDlgItem(hWnd, IDC_ASSERT_MAIL);
    if (hWndControl != NULL) {
        EnableWindow(hWndControl, FALSE);
        ShowWindow(hWndControl, SW_HIDE);
    }

    if (bApplicationIsActive) {
        SetForegroundWindow(hWnd);
    }

    SetWindowPos(hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    SetWindowPos(hWnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
}



























































// match: 0x013EFF80
// Asura_AssertDialog::ClearDialog
void Asura_AssertDialog::ClearDialog(HWND hWnd)
{
    HDC hDC = GetDC(hWnd);
    if (hDC != NULL) {
        RECT xClientRect;
        HBRUSH hBrush = static_cast<HBRUSH>(GetStockObject(LTGRAY_BRUSH));
        GetClientRect(hWnd, &xClientRect);
        FillRect(hDC, &xClientRect, hBrush);
        ReleaseDC(hWnd, hDC);
    }
}


// match: 0x013F00A0
void AsuraAssert_PlatformInitialise()
{
    InitializeCriticalSection(&g_xAssertCritSec);
}



// match: 0x013F0100
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_AssertFired(const char *file, int line, const char *condition, const char *desc, unsigned char *pucIgnore)
{
    CriticalSectionHolder CritSec(g_xAssertCritSec);
    if (g_bShuttingDown) {
        return false;
    }

    char text[8192];
    const unsigned int TIME_AND_DATE_BUFFER_SIZE = 100;
    char buffer[TIME_AND_DATE_BUFFER_SIZE];
    char buffer2[TIME_AND_DATE_BUFFER_SIZE];

    {
        SYSTEMTIME time_of_day;
        GetLocalTime(&time_of_day);
        GetDateFormatA(GetThreadLocale(), DATE_LONGDATE, &time_of_day, NULL, buffer, TIME_AND_DATE_BUFFER_SIZE - 1);
        GetTimeFormatA(GetThreadLocale(), 0, &time_of_day, NULL, buffer2, TIME_AND_DATE_BUFFER_SIZE - 1);
    }

    if (strcmp(condition, "0") == 0) {
        condition = "";
    }

    static const unsigned int uCallStackBufferSizeMax = 8192;
    char szCallStackBuffer[uCallStackBufferSizeMax + 1] = { 0 };

    {
        void *pCallStack = Asura_CallStack::Platform_CreateStackDump(2);
        if (pCallStack != NULL) {
            Asura_CallStack::Platform_GetHumanReadableStackDump(pCallStack, szCallStackBuffer, uCallStackBufferSizeMax, true);
            Asura_CallStack::Platform_DeallocStackDump(pCallStack);
        }
    }

    int iBufferPos = 0;
    Asura_PrintfToBfr(text + iBufferPos, "Assertion failed: %s\r\n\r\n%s\r\n\r\nSource file:\r\n%s @ %d\r\n", 8192 - iBufferPos, true, condition, desc, file, line);
    iBufferPos += Asura_StringUtil::GetLength(text + iBufferPos);

    if (szCallStackBuffer[0] != '\0') {
        Asura_PrintfToBfr(text + iBufferPos, "\r\nStack:\r\n%s\r\n", 8192 - iBufferPos, true, szCallStackBuffer);
        iBufferPos += Asura_StringUtil::GetLength(text + iBufferPos);
    }

    Asura_PrintfToBfr(text + iBufferPos, "Build timestamp: %s\r\nError timestamp: %s, %s.\r\n", 8192 - iBufferPos, true, Asura_BuildTimeAndDate, buffer2, buffer);
    iBufferPos += Asura_StringUtil::GetLength(text + iBufferPos);

    AsuraAssert_LogClearLog();

    __Asura_LogfileOutput(ASSERTION_LOGFILE_TXT, "--------------------------------------------------------------------------------\n\n");
    __Asura_LogfileOutput(ASSERTION_LOGFILE_TXT, text);
    __Asura_LogfileOutput(ASSERTION_LOGFILE_TXT, "\n--------------------------------------------------------------------------------\n\n\n");

    __Asura_OutputToDebugger("------------------------------------------------------------------------------------------------\n");
    __Asura_OutputToDebugger("Assertion failed: %s\n\n%s\n\n%s(%d)\n", condition, desc, file, line);
    __Asura_OutputToDebugger("------------------------------------------------------------------------------------------------\n\n");

    int value;
    if (AsuraAssert_GetIgnoreAll()) {
        AsuraAssert_RecordAssertHitWhileIgnoringAll();
        value = IDC_ASSERT_IGNORE_ALWAYS;
    }

    if (!AsuraAssert_GetIgnoreAll()) {
        Asura_Windows::PreShowDialogBox();
        value = Asura_AssertDialog::DoModal(text);
        Asura_Windows::PostShowDialogBox(value);
    }

    switch (value) {
    default:
        CopyAssertToClipboard(text);
        return true;

    case IDC_ASSERT_IGNORE_ALL:
        AsuraAssert_SetIgnoreAll(true);
        *pucIgnore = g_ucAssertIgnoreCounter;
        return false;

    case IDC_ASSERT_IGNORE_ALWAYS:
        *pucIgnore = g_ucAssertIgnoreCounter;
        return false;

    case IDC_ASSERT_IGNORE:
        return false;
    }
}































































































































































// match: 0x013F07D0
bool Asura_AssertfSetup(const char *szFile, int iLine, const char *szCondition, unsigned char *pucIgnore)
{
    if (g_pucAsuraAssertfIgnore != NULL) {
        return false;
    }
    g_szAsuraAssertfFile = szFile;
    g_iAsuraAssertfLine = iLine;
    g_szAsuraAssertfCondition = szCondition;
    g_pucAsuraAssertfIgnore = pucIgnore;
    return true;
}
// match: 0x013F0840
bool Asura_AssertfFired(const char *szFormat, ...)
{
    va_list xArgs;
    va_start(xArgs, szFormat);
    Asura_PrintfToBfr(g_szOutputBuffer, szFormat, xArgs, sizeof(g_szOutputBuffer), true);
    va_end(xArgs);

    bool bRetVal = Asura_AssertFired(g_szAsuraAssertfFile, g_iAsuraAssertfLine, g_szAsuraAssertfCondition, g_szOutputBuffer, g_pucAsuraAssertfIgnore);
    g_szAsuraAssertfFile = NULL;
    g_iAsuraAssertfLine = 0;
    g_szAsuraAssertfCondition = NULL;
    g_pucAsuraAssertfIgnore = NULL;
    return bRetVal;
}



// match: 0x013F0920
const char *Asura_Platform_Assert_GetLogFileName()
{
    return ASSERTION_LOGFILE_TXT;
}

// match: 0x013F0960
static void CopyAssertToClipboard(const char *szText)
{
    if (OpenClipboard(NULL)) {
        HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, strlen(szText) + 1);
        if (hMem != NULL) {
            char *szOut = static_cast<char *>(GlobalLock(hMem));
            strcpy(szOut, szText);
            GlobalUnlock(hMem);
            EmptyClipboard();
            SetClipboardData(CF_TEXT, hMem);
        }
        CloseClipboard();
    }
}
