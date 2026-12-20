#pragma once

#include "Core/Asura_String.h"

struct AsuraWindowsCommandLineInfo;

class Asura_Windows {
public:
    static void Initialise(HINSTANCE, HINSTANCE, const char *, int, void *const, bool);
    static void LateInitialise();
    static void Shutdown();
    static void InitialiseSymbols(void *);
    static void CheckForWindowsMessages();
    static bool RunningFullScreen();
    static void SetRunningFullScreen(bool);
    static HWND GetWindowHandle(unsigned int);
    static HINSTANCE GetWindowhInstance();
    static void GetWindowCoords(RECT *);
    static void GetWindowViewportCoords(RECT *);
    static bool IsApplicationActive();
    static bool IsPrimaryApplicationWindowActive();
    static void SetWindowSize(int, int);
    static void SetWindowPosition(int, int);
    static void MaximiseWindow();
    static void RequestMaximiseWindow();
    static bool IsMaximised();
    static LRESULT CALLBACK WindowsMessageHandler(HWND, UINT, WPARAM, LPARAM);
    static void SetPauseWhileMinimised(bool);
    static bool GetPauseWhileMinimised();
    static void SetIdlePriorityWhileMinimised(bool);
    static unsigned int GetUserNameFromPC(char *, unsigned int);
    static bool MakeUserLocalAppDataPath(char *, const char *, bool);
    static void SetCommandLineWindowStateFlags(bool, bool);
    static void GetCommandLineWindowStateFlags(bool &, bool &);
    static int GetWindowedXPos();
    static int GetWindowedYPos();
    static void SetWindowedXPos(int);
    static void SetWindowedYPos(int);
    static int GetWindowedWidth();
    static int GetWindowedHeight();
    static void SetWindowedWidth(int);
    static void SetWindowedHeight(int);
    static int WinLeftX;
    static int WinTopY;
    static int s_iWindowedXPos;
    static int s_iWindowedYPos;
    static int s_iWindowedWidth;
    static int s_iWindowedHeight;
    static bool s_bSubwindowSpecifiedOnCommandLine;
    static bool s_bFullscreenSpecifiedOnCommandLine;
    static const wchar_t *GetInputBuffer();
    static unsigned int GetSizeOfInputBuffer();
    static bool IsMainThread();
    static void UpdateWindowsCursorVisibility();
    static void PreShowDialogBox();
    static void PostShowDialogBox(int);
    static void SetWindowTitle(const char *);
    static void GetWindowTitle(char *, unsigned int);
    static void SetDefaultWindowTitle(const char *);
    static const char *GetDefaultWindowTitle();
    static void RestoreDefaultWindowTitle();
    static bool GetDesktopSize(unsigned int *, unsigned int *);
    static bool InitialiseWindow(HINSTANCE, int);
    static void DestroyWindows();
    static bool CopyToClipboard(const char *const);
    static bool CopyFromClipboard(char *const, const int);
    static void SetCommandLineWindowPosition(int, int);
    static bool GetCommandLineWindowPosition(int &, int &);
    static void SetCommandLineWindowSize(int, int);
    static bool GetCommandLineWindowSize(int &, int &);
    typedef void __cdecl OnWindowsCloseRequestFn();
    typedef void __cdecl OnWindowsEndSessionFn();
    typedef void __cdecl OnWindowsMinimiseFn();
    typedef void __cdecl OnWindowsFullscreenToggleFn();
    static void SetOnWindowsCloseRequestFunction(void (__cdecl *)());
    static void SetOnWindowsEndSessionFunction(void (__cdecl *)());
    static void SetOnWindowsMinimiseFunction(void (__cdecl *)());
    static void SetOnWindowsFullscreenToggleFunction(void (__cdecl *)());
    static void CallWindowsOnMinimiseFunction();
    static void SetDefaultWindowsFunctionPointers();
    static void SetIsCurrentWorkingDirectorySet(bool);
    static bool GetIsCurrentWorkingDirectorySet();
    static bool IsRunningUnderRemoteDesktop();
    static void OnSystemRequestedShutdown();
    static void OnSystemEndSession();
    static void OnSystemRequestedFullscreenToggle();
    static int LaunchProcess(const char *, const char *, int = 0, const char * = NULL);
private:
    static void SetIsApplicationActive(bool);
    static bool ReducePriorityWhileMinimised();
    static bool s_bFullScreen;
    static unsigned int s_uNumWindowHandles;
    static HWND *s_pxWindowHandles;
    static HINSTANCE WindowhInstance;
    static int WinWidth;
    static int WinHeight;
    static float WinScaleX;
    static float WinScaleY;
    static bool m_bApplicationIsActive;
    static char *ApplicationName;
    static bool s_bPauseWhileMinimised;
    static bool s_bIdlePriorityWhileMinimised;
    static unsigned long s_uInitialPriority;
    static unsigned long s_uMainThreadID;
    static bool s_bInitialised;
    static Asura_String s_xTitle;
    static Asura_String s_xDefaultTitle;
    static bool s_bIsMaximised;
    static bool s_bMaximiseWindowRequested;
    static bool s_bIsCurrentWorkingDirectorySet;
    static AsuraWindowsCommandLineInfo s_xCommandLineInfo;
    static void (__cdecl *s_pfnOnWindowsCloseRequest)();
    static void (__cdecl *s_pfnOnWindowsEndSession)();
    static void (__cdecl *s_pfnOnWindowsMinimise)();
    static void (__cdecl *s_pfnOnWindowsFullscreenToggle)();
};









































































// match: 0x013F17B0
inline bool Asura_Windows::GetIsCurrentWorkingDirectorySet() { return Asura_Windows::s_bIsCurrentWorkingDirectorySet; }
// match: 0x017D7B30
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (4/4 functions MATCH, target Asura_Platform_Project_Core1.obj has no .rtc contributions)
inline void Asura_Windows::SetPauseWhileMinimised(bool bPause) { Asura_Windows::s_bPauseWhileMinimised = bPause; }

// match: 0x013EF950
inline HINSTANCE Asura_Windows::GetWindowhInstance() { return WindowhInstance; }
