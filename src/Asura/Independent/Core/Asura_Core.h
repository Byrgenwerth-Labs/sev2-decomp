#pragma once

class Asura_Core {
public:
    static void EarlyInitialise();
    static void LateInitialise();
    static void Shutdown();
    static void Reset();
    static void RequestQuit();
    static void SetExitCode(int);
    static int GetExitCode();
    // match: 0x00CAD0B0
    // Asura_Core::IsMainThread
    static bool IsMainThread() { return Platform_IsMainThread(); }
    // match: 0x00F9A460
    // Asura_Core::IsInputIntercepted
    static bool IsInputIntercepted() { return Platform_IsInputIntercepted(); }
private:
    static bool ConsoleCmd_DumpMallocInfo(bool);
    static bool ConsoleCmd_DumpMallocSummary(bool);
    static void Platform_EarlyInitialise();
    static void Platform_LateInitialise();
    static void PlatformShutdown();
    static void PlatformReset();
    static bool Platform_IsMainThread();
    static bool Platform_IsInputIntercepted();
    static void PlatformProject_EarlyInitialise();
    static void PlatformProject_LateInitialise();
    typedef void __cdecl RequestQuitFn();
    static int s_iExitCode;
    static void (__cdecl *s_pfnRequestQuit)();
    static void SetRequestQuitFunction(void (__cdecl *)());
};
