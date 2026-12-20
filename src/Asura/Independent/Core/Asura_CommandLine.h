#pragma once

class Asura_CommandLine {
public:
    static bool Initialise(const char *, bool (__cdecl *)());
    static bool Initialise(int, const char **, bool (__cdecl *)());
    static void Shutdown();
    static bool GetBoolArgument(const char *);
    static bool GetIntArgument(const char *, int *);
    static bool GetUintArgument(const char *, unsigned int *);
    static unsigned int GetMultipleIntArguments(const char *, char, int *, unsigned int);
    static unsigned int GetStringArgument(const char *, char *, unsigned int);
    static void LogCommandLine();
    static void LogCommandLineActivity(const char *, ...);
    static const char *GetFileToLoadToken();

private:
    static void SetLoggedOption(unsigned int);
    static bool GetOption(const char *, unsigned int *, unsigned int *);
    static bool IsSwitch(const char);

    static char **s_aszTokens;
    static unsigned int s_uNumTokens;
    static bool s_bLastWasNewLine;
    static bool s_bInitialLoggingDone;
    static unsigned int s_auTestedOptions[128];
    static unsigned int s_uNumTestedOptions;
    static bool s_bDontLog;
};
