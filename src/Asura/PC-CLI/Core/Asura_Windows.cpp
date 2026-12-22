#include <dbghelp.h>
#include <shlobj.h>

#include "Core/Asura_Windows.h"
#include "Core/Asura_String.h"

// data: 0x01E5F568
HWND *Asura_Windows::s_pxWindowHandles = NULL;
// data: 0x01E5F56C
unsigned long Asura_Windows::s_uMainThreadID = 0;
// data: 0x01E5F570
char *Asura_Windows::ApplicationName = NULL;
// data: 0x01E5F574
float Asura_Windows::WinScaleY = 0.0f;
// data: 0x01E5F578
float Asura_Windows::WinScaleX = 0.0f;
// data: 0x01E5F57C
bool Asura_Windows::m_bApplicationIsActive = false;
// data: 0x01E5F57D
bool Asura_Windows::s_bFullScreen = false;
// data: 0x01E5F580
int Asura_Windows::WinHeight = 0;
// data: 0x01E5F584
int Asura_Windows::WinWidth = 0;
// data: 0x01E5F588
int Asura_Windows::WinTopY = 0;
// data: 0x01E5F58C
int Asura_Windows::WinLeftX = 0;
// data: 0x01E5F590
HINSTANCE Asura_Windows::WindowhInstance = NULL;
// data: 0x01E5F594
static bool g_bInitialisedSymbols = false;
// data: 0x01E5F595
bool Asura_Windows::s_bIsCurrentWorkingDirectorySet = false;
// data: 0x01E5F596
bool Asura_Windows::s_bPauseWhileMinimised = false;
// data: 0x01E5F598
void (__cdecl *Asura_Windows::s_pfnOnWindowsCloseRequest)() = NULL;
// data: 0x01E5F59C
void (__cdecl *Asura_Windows::s_pfnOnWindowsEndSession)() = NULL;
// data: 0x01E5F5A0
void (__cdecl *Asura_Windows::s_pfnOnWindowsMinimise)() = NULL;
// data: 0x01E5F5A4
void (__cdecl *Asura_Windows::s_pfnOnWindowsFullscreenToggle)() = NULL;

struct LoadModuleSymbolsCallbackData {
    HANDLE xProcessHandle;
    const char *szExePath;
};









// match: 0x013E54B0
// Asura_Windows::Initialise
void Asura_Windows::Initialise(HINSTANCE hInstance, HINSTANCE hPrevInstance, const char *szCmdLine, int nCmdShow, void *const guid, bool bFullScreen)
{
    s_uMainThreadID = GetCurrentThreadId();
}

// match: 0x013E5510
// Asura_Windows::Shutdown
void Asura_Windows::Shutdown() {}
// match: 0x013E5540
// Asura_Windows::IsApplicationActive
bool Asura_Windows::IsApplicationActive() { return m_bApplicationIsActive; }


// match: 0x013E5580
// Asura_Windows::GetWindowHandle
HWND Asura_Windows::GetWindowHandle(unsigned int uWindowIndex) { return GetConsoleWindow(); }










// match: 0x013E5A50
static BOOL CALLBACK LoadModuleSymbolsCallback(PCSTR szModuleName, DWORD64 uModuleBase, ULONG uModuleSize, PVOID pUserContext)
{
    const LoadModuleSymbolsCallbackData *pxCBData = static_cast<const LoadModuleSymbolsCallbackData *>(pUserContext);
    SymLoadModule64(pxCBData->xProcessHandle, NULL, pxCBData->szExePath, szModuleName, uModuleBase, uModuleSize);
    return TRUE;
}









// match: 0x013E55E0
// Asura_Windows::InitialiseSymbols
void Asura_Windows::InitialiseSymbols(HANDLE xProcessHandle)
{
    if (!g_bInitialisedSymbols) {
        g_bInitialisedSymbols = true;
        SymSetOptions((SymGetOptions() | SYMOPT_LOAD_LINES | SYMOPT_DEFERRED_LOADS) & ~SYMOPT_UNDNAME);
        SymInitialize(xProcessHandle, NULL, FALSE);

        char szExePath[MAX_PATH] = "";
        char szExeDir[MAX_PATH] = "";
        {
            const char *szFullCmdLine = Asura_StringUtil::StripWhitespace(GetCommandLineA(), true, false);
            const char *szPathEnd;
            if (*szFullCmdLine == '"') {
                szFullCmdLine++;
                szPathEnd = strchr(szFullCmdLine, '"');
            } else {
                szPathEnd = szFullCmdLine;
                for (; *szPathEnd; szPathEnd++) {
                    if (isspace(*szPathEnd)) {
                        break;
                    }
                }
            }
            if (szPathEnd != NULL) {
                Asura_StringUtil::Copy(szExePath, szFullCmdLine, MAX_PATH);
                szExePath[szPathEnd - szFullCmdLine] = '\0';
                {
                    Asura_StringUtil::Copy(szExeDir, szExePath, MAX_PATH);
                    char *szLastSlash = strrchr(szExeDir, '\\');
                    if (szLastSlash == NULL) {
                        szLastSlash = strrchr(szExeDir, '/');
                    }
                    if (szLastSlash != NULL && szLastSlash > szExeDir) {
                        *szLastSlash = '\0';
                    }
                }
            }
        }
        if (szExeDir[0]) {
            const unsigned int uSearchPathMaxLength = 1024;
            char szDefaultSearchPaths[uSearchPathMaxLength];
            SymGetSearchPath(xProcessHandle, szDefaultSearchPaths, uSearchPathMaxLength);
            char szUserSearchPaths[uSearchPathMaxLength];
            Asura_PrintfToBfr(szUserSearchPaths, "%s;%s", uSearchPathMaxLength, true, szExeDir, szDefaultSearchPaths);

            SymSetSearchPath(xProcessHandle, szUserSearchPaths);
        }
        {
            LoadModuleSymbolsCallbackData xCBData;
            xCBData.xProcessHandle = xProcessHandle;
            xCBData.szExePath = szExePath;
            EnumerateLoadedModules64(xProcessHandle, LoadModuleSymbolsCallback, &xCBData);
        }
    }
}









// match: 0x013E5AE0
// Asura_Windows::InitialiseWindow
bool Asura_Windows::InitialiseWindow(HINSTANCE hInstance, int nCmdShow) { return false; }
// match: 0x013E5B10
// Asura_Windows::CheckForWindowsMessages
void Asura_Windows::CheckForWindowsMessages() {}
// match: 0x013E5B40
// Asura_Windows::GetInputBuffer
const wchar_t *Asura_Windows::GetInputBuffer() { return NULL; }
// match: 0x013E5B70
// Asura_Windows::GetSizeOfInputBuffer
unsigned int Asura_Windows::GetSizeOfInputBuffer() { return 0; }
// match: 0x013E5BA0
// Asura_Windows::SetWindowSize
void Asura_Windows::SetWindowSize(int iWidth, int iHeight) {}
// match: 0x013E5BD0
// Asura_Windows::IsMainThread
bool Asura_Windows::IsMainThread() { return GetCurrentThreadId() == s_uMainThreadID; }
// match: 0x013E5C40
// Asura_Windows::PostShowDialogBox
void Asura_Windows::PostShowDialogBox(int value) {}
// match: 0x013E5C70
// Asura_Windows::PreShowDialogBox
void Asura_Windows::PreShowDialogBox() {}
// match: 0x013E5CA0
// Asura_Windows::GetDesktopSize
bool Asura_Windows::GetDesktopSize(unsigned int *puWidth, unsigned int *puHeight) { return true; }
// match: 0x013E5CD0
// Asura_Windows::SetDefaultWindowsFunctionPointers
void Asura_Windows::SetDefaultWindowsFunctionPointers() {}
// match: 0x013E5D00
// Asura_Windows::IsRunningUnderRemoteDesktop
bool Asura_Windows::IsRunningUnderRemoteDesktop() { return false; }
// match: 0x013E5D30
// Asura_Windows::MakeUserLocalAppDataPath
bool Asura_Windows::MakeUserLocalAppDataPath(char *pcMaxPathBuffer, const char *szFilename, bool bCreate)
{

    const char *szFolder = "SEV2 dedicated server";
    ASURA_ASSERT(!strstr(szFolder, "\\") && !strstr(szFolder, "/"), "should not include slashes");
    ASURA_ASSERT(!strstr(szFilename, "\\") && !strstr(szFilename, "/"), "should not include slashes");

    char acTemp[MAX_PATH];
    unsigned int uFlags = CSIDL_LOCAL_APPDATA;
    if (bCreate) {
        uFlags |= CSIDL_FLAG_CREATE;
    }

    HRESULT xResult = SHGetFolderPathAndSubDirA(NULL, uFlags, NULL, SHGFP_TYPE_DEFAULT, szFolder, acTemp);
    if (SUCCEEDED(xResult)) {
        Asura_PrintfToBfr(pcMaxPathBuffer, "%s\\%s", MAX_PATH, true, acTemp, szFilename);
        return true;
    }



    ASURA_ASSERT(HRESULT_CODE(xResult) == ERROR_PATH_NOT_FOUND && !bCreate, "failed to get user local appdata folder");
    *pcMaxPathBuffer = '\0';
    return false;
}
// match: 0x013E6030
void Asura_Windows::SetWindowTitle(const char *szTitle)
{
    BOOL bWorked = SetConsoleTitleA(szTitle);



    ASURA_ASSERT(bWorked, "Failed to set console title");
}
// match: 0x013E60F0
// Asura_Windows::GetUserNameFromPC
unsigned int Asura_Windows::GetUserNameFromPC(char *szUserNameBuffer, unsigned int uUserNameBufferLength)
{
    unsigned long uLength;
    if (szUserNameBuffer != NULL) {
        uLength = uUserNameBufferLength;
        if (!GetUserNameA(szUserNameBuffer, &uLength)) {
            uLength = 0;
            *szUserNameBuffer = '\0';
        }
    } else {
        uLength = 0;
    }
    return uLength;
}








// match: 0x013E61C0
// Asura_Windows::LaunchProcess
int Asura_Windows::LaunchProcess(const char *szExe, const char *szParams, int iWaitTime, const char *szWorkingDir)
{
    ASURA_ASSERT(0, "Launch Process not supported in CLI builds.");
    return 0;
}
