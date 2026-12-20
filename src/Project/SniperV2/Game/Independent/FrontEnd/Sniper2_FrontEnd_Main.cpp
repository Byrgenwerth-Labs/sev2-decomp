#include "FrontEnd/Sniper2_FrontEnd_Main.h"
#include "FrontEnd/Sniper2_FrontEnd_LeaderBoards.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "FrontEnd/Sniper2_FrontEnd_3DMenuHandler.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "Network/Asura_NetLinkManager.h"
#include "Interface/Asura_CommandConsole.h"
#include "Camera/Asura_Camera.h"
#include "Camera/Asura_Frustum_Planes.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Asura_Entity.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Mempool.h"
#include "Visibility/Asura_Visibility_System.h"
#include "Rendering/Asura_RenderStates.h"
#include "Input/Asura_Input.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Network_Session.h"




// match: 0x01669B80
// Sniper2_FrontEnd_Main::AddCommands
void Sniper2_FrontEnd_Main::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"FrontEnd.Main.OnInit", Sniper2_FrontEnd_Main::Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Main.OnUpdate", Sniper2_FrontEnd_Main::Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Main.OnDeInit", Sniper2_FrontEnd_Main::Cmd_OnDeInit);

    Asura_CommandConsole::AddCmd(L"FrontEnd.Main.OnCoopPressed", Sniper2_FrontEnd_Main::Cmd_OnCoopPressed);
    Asura_CommandConsole::AddCmd(L"FrontEnd.Main.OnLeaderboardsPressed", Sniper2_FrontEnd_Main::Cmd_OnLeaderboardsPressed);
}
// match: 0x01669C30
bool Sniper2_FrontEnd_Main::Cmd_OnInit(bool bHelp)
{
    if (!bHelp) {

        Sniper2_FrontEnd_Main::s_bLeaderboardsRequested = false;

    } else {

        Asura_CommandConsole::PrintRaw(L"Main menu initialisation");
    }

    return true;
}
// match: 0x01669CA0
bool Sniper2_FrontEnd_Main::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp) {


        if (Asura_NetLinkManager::HasError() || Asura_NetLinkManager::IsDisconnected()) {

            Sniper2_FrontEnd_Main::s_bLeaderboardsRequested = false;
        }


        if (Sniper2_FrontEnd_Main::s_bLeaderboardsRequested) {

            if (Asura_NetLinkManager::IsConnected(ASURA_NETLINK_BASIC)) {
                Asura_GUIMenu_Menu_Page *pxLeaderboards;
                Sniper2_FrontEnd_Main::s_bLeaderboardsRequested = false;
                Asura_GUIMenu_System::CloseAllMenuPages(false);
                Asura_GUIMenu_System::OpenMenuPage(0xA024A773, true, true);
                pxLeaderboards = Asura_GUIMenu_System::GetMenuPageByID(0xA024A773);
                if (pxLeaderboards != NULL) {

                    pxLeaderboards->SetBackMenuHash(0x45EB29D6, 0u);
                }
                Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_MAINLEADERBOARDS_CUTSCENE, false, false);
            }
        } else {
            if (Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL)) {


                Asura_GUIMenu_System::CloseAllMenuPages(false);
                Asura_GUIMenu_System::OpenMenuPage(0xC0D6DF5A, true, true);
                Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_MAINMULTIPLAYER_CUTSCENE, false, false);
            }
        }
    } else {

        Asura_CommandConsole::PrintRaw(L"Main menu update");
    }

    return true;
}
// match: 0x01669E10
bool Sniper2_FrontEnd_Main::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp) {


        Sniper2_FrontEnd_Main::s_bLeaderboardsRequested = false;

    } else {

        Asura_CommandConsole::PrintRaw(L"Main menu shutdown");
    }

    return true;
}
// match: 0x01669E80
bool Sniper2_FrontEnd_Main::Cmd_OnCoopPressed(bool bHelp)
{
    if (!bHelp) {

        if (!Asura_NetLinkManager::IsConnected(ASURA_NETLINK_FULL)) {


            Asura_NetLinkManager::Connect(0);

        } else {


            Asura_GUIMenu_System::CloseAllMenuPages(false);
            Asura_GUIMenu_System::OpenMenuPage(0xC0D6DF5A, true, true);
            Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_MAINMULTIPLAYER_CUTSCENE, false, false);
        }


        Sniper2_FrontEnd_Main::s_bLeaderboardsRequested = false;

    } else {

        Asura_CommandConsole::PrintRaw(L"Responds to a Coop menu button press");
    }

    return true;
}
// match: 0x01669F50
bool Sniper2_FrontEnd_Main::Cmd_OnLeaderboardsPressed(bool bHelp)
{
    if (!bHelp) {

        if (Asura_NetLinkManager::IsConnecting()) {


            Sniper2_FrontEnd_Main::s_bLeaderboardsRequested = true;

        } else if (Asura_NetLinkManager::IsDisconnected()) {


            Asura_NetLinkManager::Connect(4);
            Sniper2_FrontEnd_Main::s_bLeaderboardsRequested = true;

        } else {

            Sniper2_FrontEnd_Main::s_bLeaderboardsRequested = false;
            Asura_GUIMenu_System::CloseAllMenuPages(false);
            Asura_GUIMenu_System::OpenMenuPage(0xA024A773, true, true);
            Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_MAINLEADERBOARDS_CUTSCENE, false, false);
        }

    } else {

        Asura_CommandConsole::PrintRaw(L"Responds to a Leaderboard menu button press");
    }

    return true;
}
// match: 0x0166A030
bool Sniper2_FrontEnd_Main::RequestedBasicConnection()
{

    if (Sniper2_FrontEnd_Main::s_bLeaderboardsRequested) {

        return true;
    }

    if (Sniper2_FrontEnd_Leaderboards::InLeaderboards()) {

        return true;
    }

    return false;
}

// data: 0x01E669EE
bool Sniper2_FrontEnd_Main::s_bLeaderboardsRequested;
