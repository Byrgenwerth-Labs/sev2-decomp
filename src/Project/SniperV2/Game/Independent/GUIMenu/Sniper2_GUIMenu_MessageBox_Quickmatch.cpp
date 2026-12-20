#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Quickmatch.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "FrontEnd/Sniper2_FrontEnd_3DMenuHandler.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Online/Asura_Matchmaking_System.h"



















// match: 0x017BED90
// Sniper2_GUIMenu_MessageBox_Quickmatch::Sniper2_GUIMenu_MessageBox_Quickmatch
Sniper2_GUIMenu_MessageBox_Quickmatch::Sniper2_GUIMenu_MessageBox_Quickmatch()
    : Asura_GUIMenu_MessageBox(80u, Asura_GUIMenu_MessageBox::PRIORITY_HIGH, 0u, NULL)
{
}

// match: 0x017BEED0
// Sniper2_GUIMenu_MessageBox_Quickmatch::OnPopulate
bool Sniper2_GUIMenu_MessageBox_Quickmatch::OnPopulate()
{
    const wchar_t *wszTitle = Asura_HashedLocalisedText::GetString(0x33155Fu, 0x6457E34Fu);
    const wchar_t *wszOutput = Sniper2_FrontEnd_Lobby::GetLastMatchmakingOutput();
    Asura_CommandConsole::Printf(L"%s\n%s", wszTitle, wszOutput);

    return true;
}

// match: 0x017BEF60
// Sniper2_GUIMenu_MessageBox_Quickmatch::OnUpdate
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Quickmatch::OnUpdate()
{
    if (Asura_Lobby_System::IsInvitationPending()) {
        return OnClickCancel();
    }

    if (Asura_Matchmaking_System::IsFinished()) {
        if (Asura_Lobby_System::GetLobby()) {
            Asura_GUIMenu_System::CloseAllMenuPages(false);
            if (Asura_GUIMenu_System::OpenMenuPage(0xE214AF19u, true, true)) {
                Asura_GUIMenu_Menu_Page *pxPage = Asura_GUIMenu_System::GetMenuPageByID(0xE214AF19u);
                if (pxPage != NULL) {
                    unsigned int uBackgroundMenuHash = 0xC0D6DF5Au;
                    pxPage->SetBackMenuHash(uBackgroundMenuHash, 0u);
                }
            }

            Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_SEARCHING_PREGAME, false, false);

            return Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
        }
    }
    return Asura_GUIMenu_MessageBox::RETV_CONTINUE_UPDATING;
}

// match: 0x017BF070
// Sniper2_GUIMenu_MessageBox_Quickmatch::OnClickCancel
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Quickmatch::OnClickCancel()
{
    Asura_GUIMenu_System::CloseAllMenuPages(false);
    Asura_GUIMenu_System::OpenMenuPage(0xBC024757u, true, true);
    Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szSNIPER2_SEARCHING_QUICKMATCH, false, false);
    Asura_GUIMenu_Menu_Page *pxPage = Asura_GUIMenu_System::GetMenuPageByID(0xBC024757u);
    if (pxPage != NULL) {
        pxPage->SetBackMenuHash(0xC0D6DF5Au, 0u);
    }
    return Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
}

// match: 0x017BF130
// Sniper2_GUIMenu_MessageBox_Quickmatch::OnOpen
void Sniper2_GUIMenu_MessageBox_Quickmatch::OnOpen()
{
    Sniper2_FrontEnd_Lobby::Filter_Update();

    Asura_Matchmaking_System::Start();
}

// match: 0x017BF190
// Sniper2_GUIMenu_MessageBox_Quickmatch::OnClose
void Sniper2_GUIMenu_MessageBox_Quickmatch::OnClose()
{
    Asura_Matchmaking_System::Cancel();
    Sniper2_FrontEnd_Lobby::Filter_DeInit();
}

// match: 0x017BF1F0
// Sniper2_GUIMenu_MessageBox_Quickmatch::ShouldOpen
bool Sniper2_GUIMenu_MessageBox_Quickmatch::ShouldOpen()
{
    return false;
}

// data: 0x01E6AB80
Sniper2_GUIMenu_MessageBox_Quickmatch Sniper2_GUIMenu_MessageBox_Quickmatch::s_xQuickmatchMsgBox;
