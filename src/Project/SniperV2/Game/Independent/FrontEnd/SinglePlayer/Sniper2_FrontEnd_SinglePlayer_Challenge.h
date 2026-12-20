#pragma once

// pdbx: 0x24D13, 1 bytes
class Sniper2_FrontEnd_SinglePlayer_Challenge {
public:
    static void AddCommands();
    static void AddVariables();
    static unsigned int GetCurrentChallengeMission();
    // match: 0x0166EA10
    static void ResetCurrentChallengeMission() { s_uSelectedChallengeMissionHash = 0u; }
private:
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Challenge_PopulateMapList(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Challenge_PopulateGameTypeList(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool s_bMapIndexForFilterChanged;
    static int s_iMapIndexForFilter;
    static bool s_bGameTypeIndexForFilterChanged;
    static int s_iGameTypeIndexForFilter;
    static unsigned int s_uSelectedChallengeMissionHash;
};
