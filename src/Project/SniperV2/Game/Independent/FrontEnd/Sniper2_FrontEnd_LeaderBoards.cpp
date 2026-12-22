#include "FrontEnd/Sniper2_FrontEnd_LeaderBoards.h"
#include "FrontEnd/Sniper2_FrontEnd_3DMenuHandler.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "Core/Sniper2_Settings.h"
#include "Network/Sniper2_Leaderboards.h"
#include "Network/Sniper2_Stats.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Online/Asura_Leaderboards.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "Camera/Asura_Camera.h"

// data: 0x01E66844
unsigned int Sniper2_FrontEnd_Leaderboards::s_uCurrentRow;
// data: 0x01E66848
bool Sniper2_FrontEnd_Leaderboards::s_bInLeaderboards;












// match: 0x0165A810
// Sniper2_FrontEnd_Leaderboards::AddCommands
void Sniper2_FrontEnd_Leaderboards::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"FrontEnd.Leaderboards.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Leaderboards.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Leaderboards.OnDeInit", Cmd_OnDeInit);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Leaderboards.OnBack", Cmd_OnBack);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Leaderboards.ToggleLeaderboards", Cmd_ToggleLeaderboards);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Leaderboards.ToggleLeaderboardsBack", Cmd_ToggleLeaderboardsBack);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Leaderboards.PopulateStatName", Cmd_PopulateStatName);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Leaderboards.PopulateLeaderboardTitle", Cmd_PopulateLeaderboardTitle);
}
// match: 0x0165A910
void Sniper2_FrontEnd_Leaderboards::AddVariables()
{
    Asura_CommandConsole::AddVar(L"FrontEnd.Leaderboards.Row", &s_uCurrentRow, 0u, 0x7FFFFFFF);
}
// match: 0x0165A970
bool Sniper2_FrontEnd_Leaderboards::Cmd_OnInit(const char *szArg, bool bInterrogate, bool bHelp)
{
    if (!bHelp) {


        if (Asura_NetLinkManager::IsConnected(ASURA_NETLINK_BASIC)) {

            Asura_Leaderboard_System::Initialise(false);
            s_bInLeaderboards = true;
        }

        Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szArg, bInterrogate, bHelp);

    } else {

        Asura_CommandConsole::PrintRaw(L"Leaderboards menu initialisation");
    }

    return true;
}
// match: 0x0165AA20
bool Sniper2_FrontEnd_Leaderboards::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp) {


        if (Asura_NetLinkManager::IsConnected(ASURA_NETLINK_BASIC)) {

            Asura_Leaderboard_System::Update(false);

        } else {


            Asura_GUIMenu_Menu_Page *pxPageToBackFrom = Asura_GUIMenu_System::GetMenuPageByID(0xA024A773);
            if (pxPageToBackFrom != NULL) {

                pxPageToBackFrom->BackOut();
            }

            Asura_GUIMenu_System::CloseAllMenuPages(false);
        }



    } else {

        Asura_CommandConsole::PrintRaw(L"Leaderboards menu update");
    }

    return true;
}
// match: 0x0165AAE0
bool Sniper2_FrontEnd_Leaderboards::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp) {


        if (Asura_NetLinkManager::IsConnected(ASURA_NETLINK_BASIC)) {

            Asura_Leaderboard_System::Shutdown(false);
        }


        s_bInLeaderboards = false;

    } else {

        Asura_CommandConsole::PrintRaw(L"Leaderboards menu shutdown");
    }

    return true;
}
// match: 0x0165AB70
bool Sniper2_FrontEnd_Leaderboards::Cmd_OnBack(const char *szArg, bool bInterrogate, bool bHelp)
{
    if (!bHelp) {


        if (Sniper2_Settings::IsSinglePlayer()) {

            Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_LEADERBOARDS_MAINMENU, false, false);

        } else {

            Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_LEADERBOARDS_MULTIPLAYER, false, false);
        }

    } else {

        Asura_CommandConsole::PrintRaw(L"Leaderboards menu transition back");
    }

    return true;
}
// match: 0x0165AC10
bool Sniper2_FrontEnd_Leaderboards::Cmd_ToggleLeaderboards(bool bHelp)
{
    if (!bHelp) {


        unsigned int uCurrentLB = Asura_Leaderboard_System::GetCurrentLeaderboardIndex();
        uCurrentLB = (uCurrentLB + 1) % 31;
        Asura_Leaderboard_System::SetCurrentLeaderboard(uCurrentLB, false, false);


    } else {

        Asura_CommandConsole::PrintRaw(L"Swap to the next leaderboard");
    }

    return true;
}
// match: 0x0165ACB0
bool Sniper2_FrontEnd_Leaderboards::Cmd_ToggleLeaderboardsBack(bool bHelp)
{
    if (!bHelp) {


        unsigned int uCurrentLB = Asura_Leaderboard_System::GetCurrentLeaderboardIndex();
        uCurrentLB = (uCurrentLB + 30) % 31;
        Asura_Leaderboard_System::SetCurrentLeaderboard(uCurrentLB, false, false);


    } else {

        Asura_CommandConsole::PrintRaw(L"Swap to the previous leaderboard");
    }

    return true;
}
// match: 0x0165AD50
bool Sniper2_FrontEnd_Leaderboards::Cmd_PopulateStatName(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (!bHelp && !bInterrogate) {


        unsigned int uCurrentLB = Asura_Leaderboard_System::GetCurrentLeaderboardIndex();
        unsigned int uNumberStats = Asura_Leaderboard_System::Project_GetNumLeaderboardColumns(uCurrentLB);
        if (uElementIndex < uNumberStats) {

            unsigned int uStatID = Sniper2_Leaderboards::GetAssociatedStatID(uCurrentLB, uElementIndex);
            const wchar_t *wszStatLocalisedName = Sniper2_Stats::GetLocalisedNameFromStatID(uStatID);
            if (wszStatLocalisedName != NULL) {

                Asura_CommandConsole::PrintRaw(wszStatLocalisedName);

            } else {


                Asura_CommandConsole::Printf("Stat %d (ID: %d)", uElementIndex, uStatID);
            }
            return true;
        }


    } else {

        Asura_CommandConsole::PrintRaw(L"Print the stat name for the column index");
    }
    return false;
}
// match: 0x0165AE50
// Sniper2_FrontEnd_Leaderboards::Cmd_PopulateLeaderboardTitle
bool Sniper2_FrontEnd_Leaderboards::Cmd_PopulateLeaderboardTitle(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (!bHelp && !bInterrogate) {


        unsigned int uCurrentLB = Asura_Leaderboard_System::GetCurrentLeaderboardIndex();
        const wchar_t *wszTitleLocalisedName = Sniper2_Leaderboards::GetLeaderboardTitleLocalisedText(uCurrentLB);
        if (wszTitleLocalisedName != NULL) {

            Asura_CommandConsole::PrintRaw(wszTitleLocalisedName);
        }
        return true;
    }

    return false;
}
