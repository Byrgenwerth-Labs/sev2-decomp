#include "FrontEnd/Sniper2_FrontEnd_NetworkError.h"
#include "Interface/Asura_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Network/Asura_NetLinkManager.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"















// match: 0x0166C1A0
void Sniper2_FrontEnd_NetworkError::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"FrontEnd.NetworkError.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"FrontEnd.NetworkError.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"FrontEnd.NetworkError.OnDeInit", Cmd_OnDeInit);

    Asura_CommandConsole::AddCmd(L"FrontEnd.NetworkError.OnContinuePressed", Cmd_OnContinuePressed);
}
// match: 0x0166C240
bool Sniper2_FrontEnd_NetworkError::Cmd_OnInit(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target jumps over the help text on the empty non-help path


    } else {

        Asura_CommandConsole::PrintRaw(L"NetworkError menu initialisation");
    }

    return true;
}
// match: 0x0166C2A0
bool Sniper2_FrontEnd_NetworkError::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target jumps over the help text on the empty non-help path


    } else {

        Asura_CommandConsole::PrintRaw(L"NetworkError menu update");
    }

    return true;
}
// match: 0x0166C300
bool Sniper2_FrontEnd_NetworkError::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target jumps over the help text on the empty non-help path



    } else {

        Asura_CommandConsole::PrintRaw(L"NetworkError menu shutdown");
    }

    return true;
}
// match: 0x0166C360
bool Sniper2_FrontEnd_NetworkError::Cmd_OnContinuePressed(bool bHelp)
{
    if (!bHelp) {

        Asura_GUIMenu_System::CloseAllMenuPages(false);
        unsigned int uNextMenu = 0xC0D6DF5A;
        if (Asura_NetLinkManager::HasConnectionDropped() || Asura_NetLinkManager::HasConnectionFailed()) {

            uNextMenu = 0x42F0E8A4;
        }
        Asura_GUIMenu_System::OpenMenuPage(uNextMenu, true, false);

    } else {

        Asura_CommandConsole::PrintRaw(L"Closes the network error menu, advances to the appropriate menu");
    }

    return true;
}
