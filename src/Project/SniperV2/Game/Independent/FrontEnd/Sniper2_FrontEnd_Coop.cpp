#include "FrontEnd/Sniper2_FrontEnd_Coop.h"
#include "FrontEnd/Sniper2_FrontEnd_3DMenuHandler.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "Interface/Asura_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Network/Online/Asura_Lobby.h"















// match: 0x01658400
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
// Sniper2_FrontEnd_Coop::AddCommands
void Sniper2_FrontEnd_Coop::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"FrontEnd.Coop.OnInit", Sniper2_FrontEnd_Coop::Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Coop.OnUpdate", Sniper2_FrontEnd_Coop::Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Coop.OnDeInit", Sniper2_FrontEnd_Coop::Cmd_OnDeInit);
}
// match: 0x01658490
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
// Sniper2_FrontEnd_Coop::Cmd_OnInit
bool Sniper2_FrontEnd_Coop::Cmd_OnInit(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target emits jne +2 / jmp over else for empty if (!bHelp)
    } else {
        Asura_CommandConsole::PrintRaw(L"Coop menu initialisation");
    }

    return true;
}
// match: 0x016584F0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
// Sniper2_FrontEnd_Coop::Cmd_OnUpdate
bool Sniper2_FrontEnd_Coop::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp) {
        if (!Asura_GUIMenu_MessageBox_System::IsAnyMsgBoxOpen()) {
            if (Asura_Lobby_System::GetState() == ASURA_LOBBY_STATE_PRE_GAME) {
                if (Asura_GUIMenu_System::GetFocusedMenuHashID() == 0xC0D6DF5A) {
                    if (!Sniper2_FrontEnd_3DMenuHandler::GetIsTransitionCutscene()) {
                        Asura_GUIMenu_System::OpenMenuPage(0xE214AF19, true, true);
                        Asura_GUIMenu_System::CloseMenuPage(0xC0D6DF5A, false);
                        Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_MULTIPLAYER_PREGAME_CUTSCENE, false, false);
                    }
                }
            }
        }
    } else {
        Asura_CommandConsole::PrintRaw(L"Coop menu update");
    }
    return true;
}
// match: 0x016585D0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
// Sniper2_FrontEnd_Coop::Cmd_OnDeInit
bool Sniper2_FrontEnd_Coop::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp) { // RULE-EXCEPTION: R17, target emits jne +2 / jmp over else for empty if (!bHelp)
    } else {
        Asura_CommandConsole::PrintRaw(L"Coop menu shutdown");
    }
    return true;
}
