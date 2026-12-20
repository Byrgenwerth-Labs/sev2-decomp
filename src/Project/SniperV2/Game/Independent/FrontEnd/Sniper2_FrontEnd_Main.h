#pragma once

// guess: Sniper2_FrontEnd_Main: out-of-line functions in Sniper2_FrontEnd_Main.cpp (7)
// pdbx: 0xF1A8, 1 bytes
class Sniper2_FrontEnd_Main {
public:
    static void AddCommands();
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_OnCoopPressed(bool bHelp);
    static bool Cmd_OnLeaderboardsPressed(bool bHelp);
    static bool RequestedBasicConnection();
private:
    static bool s_bLeaderboardsRequested;
};
