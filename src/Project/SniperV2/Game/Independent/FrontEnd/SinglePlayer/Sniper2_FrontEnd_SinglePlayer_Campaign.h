#pragma once

// guess: Sniper2_FrontEnd_SinglePlayer_Campaign: out-of-line functions in Sniper2_FrontEnd_SinglePlayer_Campaign.cpp (12)
// pdbx: 0x24D1B, 1 bytes
class Sniper2_FrontEnd_SinglePlayer_Campaign {
public:
    static void AddCommands();
    static void AddVariables();
private:
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_OnContinuePressed(bool bHelp);
    static bool Cmd_OnNewGamePressed(bool bHelp);
    static bool Cmd_OnMissionSelectPressed(bool bHelp);
    static bool Cmd_AllowMissionSelect(bool bHelp);
    static bool Cmd_PopulateBottlesFound(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulatePlayedTime(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static void GoToAndOpenDifficultyMenu();
    static bool s_bCanContinue;
};
