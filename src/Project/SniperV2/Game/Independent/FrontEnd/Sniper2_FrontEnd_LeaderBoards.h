#pragma once

// pdbx: 0x24D1F, 1 bytes
class Sniper2_FrontEnd_Leaderboards {
public:
    static void AddCommands();
    static void AddVariables();
    static bool Cmd_OnInit(const char *szArg, bool bInterrogate, bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_OnBack(const char *szArg, bool bInterrogate, bool bHelp);
    static bool Cmd_ToggleLeaderboards(bool bHelp);
    static bool Cmd_ToggleLeaderboardsBack(bool bHelp);
    static bool Cmd_PopulateStatName(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateLeaderboardTitle(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool InLeaderboards();
private:
    static bool s_bInLeaderboards;
    static unsigned int s_uCurrentRow;
};











// match: 0x0166A0A0
inline bool Sniper2_FrontEnd_Leaderboards::InLeaderboards() { return s_bInLeaderboards; }
