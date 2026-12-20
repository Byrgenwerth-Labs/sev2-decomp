#include "FrontEnd/Sniper2_FrontEnd_MainMenu.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Steamworks/Asura_PC_SteamworksConfig.h"
























// match: 0x0166A0E0
void Sniper2_FrontEnd_MainMenu::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddCmd(L"Frontend.SplashScreenExit", Cmd_SplashScreenExit);
    Asura_CommandConsole::AddCmd(L"Frontend.IsInvitationPending", Cmd_IsInvitationPending);
    Asura_CommandConsole::AddCmd(L"Frontend.MainMenu.MultiplayerOnInit", Cmd_MultiplayerOnInit);
}

// match: 0x0166A170
bool Sniper2_FrontEnd_MainMenu::IsInvitedToGame()
{
    bool bInvited = Asura_Lobby_System::WasInvitedToGame();

    bInvited |= Asura_PC_SteamworksConfig::IsConfigured() && Asura_PC_SteamworksConfig::IsJoiningLobby();

    return bInvited;
}

// match: 0x0166A250
bool Sniper2_FrontEnd_MainMenu::Cmd_SplashScreenExit(bool bHelp)
{
    if (bHelp) {

        return true;
    }

    return true;
}

// match: 0x0166A290
bool Sniper2_FrontEnd_MainMenu::Cmd_IsInvitationPending(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf("Returns true if a party or lobby invitation is pending.");
    } else {

        Asura_CommandConsole::Printf(Sniper2_FrontEnd_Lobby::IsRequested() ? L"1" : L"0");
    }

    return true;
}

// match: 0x0166A330
bool Sniper2_FrontEnd_MainMenu::Cmd_MultiplayerOnInit(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf("Resets any flags required for multiplayer menus.");
    } else {

        Sniper2_FrontEnd_Lobby::ClearLobbyRequest();
    }

    return true;
}
