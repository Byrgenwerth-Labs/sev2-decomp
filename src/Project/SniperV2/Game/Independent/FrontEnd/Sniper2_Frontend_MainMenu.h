#pragma once

// guess: Sniper2_FrontEnd_MainMenu: out-of-line functions in Sniper2_Frontend_MainMenu.cpp (5)
// pdbx: 0x238BE, 1 bytes
class Sniper2_FrontEnd_MainMenu {
public:
    static void AddConsoleCmdsAndVars();
    static bool IsInvitedToGame();
private:
    static bool Cmd_SplashScreenExit(bool bHelp);
    static bool Cmd_IsInvitationPending(bool bHelp);
    static bool Cmd_MultiplayerOnInit(bool bHelp);
};
