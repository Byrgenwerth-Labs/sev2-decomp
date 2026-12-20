#pragma once
























class Asura_PCCLI_Manager {
public:
    static void EarlyCommandLineCheck();
    static void LateCommandLineCheck();
    static bool Initialise(char *&);
    static void Shutdown();
    static void Update();
    static void UpdateFrontEnd();
    static bool ConsoleCmd_ExecConfig(const wchar_t *, bool, bool);
    static bool ConsoleCmd_IP(const wchar_t *, bool, bool);
    static bool ConsoleCmd_ListPlayers(bool);
    // match: 0x017DA260
    // Asura_PCCLI_Manager::SetHosting
    static void SetHosting(bool bHosting) { s_bIsHosting = bHosting; }
    static void SetJoining(bool);
    // match: 0x017DA2A0
    // Asura_PCCLI_Manager::IsHosting
    static bool IsHosting() { return s_bIsHosting; }
    static bool IsJoining();
    static bool GetIPToBindTo(char *, unsigned int);
    static void ParseCommandLine();

private:
    static void Project_EarlyInitialise();
    static void Project_LateInitialise();
    static bool Project_DisplayIntroText();
    static void Project_Update();
    static void Project_AddConsoleCommands();
    static bool Project_ShouldExecuteDefaultConfig();
    static bool Project_ShouldParseCommandLine();
    static void PerformCommandLineActions(char *);
    static bool ProcessCommandLine(char *, bool);
    static bool ProcessCommandLine(int, const char **, bool);

    static char s_acBindtoIPAddress[16];
    static int s_iBotsToSpawn;
    static int s_iAutomatchTestingBotsToSpawn;
    static unsigned int s_uNextBotSpawnTime;
    static bool s_bPlayingOnline;
    static bool s_bIsHosting;
    static bool s_bJoinRequested;
    static char *s_szCommandLine;
};
