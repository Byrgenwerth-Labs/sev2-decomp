#pragma once

// guess: Sniper2_FrontEnd_InGame_Pause: out-of-line functions in Sniper2_FrontEnd_InGame_Pause.cpp (8)
// pdbx: 0x24CFA, 1 bytes
class Sniper2_FrontEnd_InGame_Pause {
public:
    static void AddCommands();
    static void AddVariables();
    static void SendPauseRequestMessage();
private:
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_OnBack(bool bHelp);
    static bool Cmd_OnBackRequest(bool bHelp);
    static bool Cmd_PopulateGodButtonText(unsigned int, bool, bool);
    static bool Cmd_PopulateInvisibilityButtonText(unsigned int, bool, bool);
    static bool Cmd_PopulateDisableFootstepsButtonText(unsigned int, bool, bool);
    static bool s_bRemotePause;
};
