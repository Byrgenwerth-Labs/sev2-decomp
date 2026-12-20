#include "FrontEnd/Sniper2_FrontEnd_CreatingGame.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "Interface/Asura_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Network/Online/Asura_Lobby.h"

















// match: 0x01658630
void Sniper2_FrontEnd_CreatingGame::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"FrontEnd.CreatingGame.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"FrontEnd.CreatingGame.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"FrontEnd.CreatingGame.OnDeInit", Cmd_OnDeInit);
}

// match: 0x016586C0
bool Sniper2_FrontEnd_CreatingGame::Cmd_OnInit(bool bHelp)
{
    if (!bHelp) {

        Sniper2_FrontEnd_Lobby::CreateLobby();
        Asura_GUIMenu_System::CloseAllMenuPages(false);
        Asura_GUIMenu_System::OpenMenuPage(0xE214AF19u, true, true);
    } else {

        Asura_CommandConsole::PrintRaw(L"CreatingGame menu initialisation");
    }

    return true;
}

// match: 0x01658750
bool Sniper2_FrontEnd_CreatingGame::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp) {

        if (Asura_Lobby_System::GetLobby() && Asura_Lobby_System::IsHost() && !Asura_Lobby_System::IsCreating()) {

            Asura_GUIMenu_System::CloseAllMenuPages(false);
            Asura_GUIMenu_System::OpenMenuPage(0xE214AF19u, true, true);
        } else if (Asura_Lobby_System::GetErrorCode()) {

            Asura_GUIMenu_System::CloseAllMenuPages(false);
            Asura_GUIMenu_System::OpenMenuPage(0x5991EC74u, true, true);
        }
    } else {

        Asura_CommandConsole::PrintRaw(L"CreatingGame menu update");
    }

    return true;
}

// match: 0x01658830
bool Sniper2_FrontEnd_CreatingGame::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target emits jne +2 / jmp over else for empty if (!bHelp)

    } else {

        Asura_CommandConsole::PrintRaw(L"CreatingGame menu shutdown");
    }

    return true;
}
