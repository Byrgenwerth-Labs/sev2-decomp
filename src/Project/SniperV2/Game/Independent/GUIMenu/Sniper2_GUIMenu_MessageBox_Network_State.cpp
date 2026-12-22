#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Network_State.h"
#include "Core/Sniper2_Game.h"
#include "FileAccess/Asura_AsyncLoader.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Online/Asura_Lobby.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"


















// match: 0x017BE520
Sniper2_GUIMenu_MessageBox_Network_State::Sniper2_GUIMenu_MessageBox_Network_State()
    : Asura_GUIMenu_MessageBox(BUTTON_CONTINUE, PRIORITY_LOW, 0, NULL)
{
}

// match: 0x017BE660
const wchar_t *Sniper2_GUIMenu_MessageBox_Network_State::GetNDRText(unsigned int uStatus)
{
    return NULL;
}

// match: 0x017BE6A0
bool Sniper2_GUIMenu_MessageBox_Network_State::OnPopulate()
{
    const wchar_t *wszText = L"A Game Error Occurred";

    if ((GetFlags() & STYLE_ACTIVITY) == 0) {
        Asura_CommandConsole::Printf(L"%s\n Debug Code 0x%03x", wszText, Sniper2_Game::GetReasonForDisconnection());
    } else {
        Asura_CommandConsole::PrintRaw(wszText);
    }

    return true;
}

// match: 0x017BE770
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Network_State::OnUpdate()
{
    if (Asura_Lobby_System::GetLobby() == NULL) {
        Sniper2_Game::ClearReasonForDisconnection();
        return RETV_JUST_CLOSE_MSGBOX;
    }

    return RETV_CONTINUE_UPDATING;
}

// match: 0x017BE7E0
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Network_State::OnClickOK()
{
    Sniper2_Game::ClearReasonForDisconnection();
    return RETV_JUST_CLOSE_MSGBOX;
}

// match: 0x017BE840
bool Sniper2_GUIMenu_MessageBox_Network_State::ShouldOpen()
{
    if (!Asura_AsyncLoader::IsComplete()
        || Asura_GUIMenu_System::GetFocusedMenuHashID() == 0
        || Asura_GUIMenu_System::IsMenuPageClosingByID(Asura_GUIMenu_System::GetFocusedMenuHashID())) {
        return false;
    }

    return (Sniper2_Game::GetReasonForDisconnection() != 0) && (Asura_Lobby_System::GetLobby() != NULL);
}

// data: 0x01E6AB2C
Sniper2_GUIMenu_MessageBox_Network_State Sniper2_GUIMenu_MessageBox_Network_State::s_xNetworkMsgBox;
