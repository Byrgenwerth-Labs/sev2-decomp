#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Netlink_State.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Game.h"
#include "FileAccess/Asura_AsyncLoader.h"
#include "FrontEnd/Sniper2_FrontEnd.h"
#include "FrontEnd/Sniper2_FrontEnd_Main.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Online/Asura_Lobby.h"



















// match: 0x017BDA20
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Sniper2_GUIMenu_MessageBox_Netlink_State::Sniper2_GUIMenu_MessageBox_Netlink_State()
    : Asura_GUIMenu_MessageBox(64u, Asura_GUIMenu_MessageBox::PRIORITY_VERY_HIGH, 0u, NULL), m_uInitialNetlinkStatus(0u), m_uInitialNetlinkLevel(0u)
{
}
// match: 0x017BDB70
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
const wchar_t *Sniper2_GUIMenu_MessageBox_Netlink_State::GetNetlinkText(unsigned int uStatus)
{
    switch (uStatus) {
    case 5u: {
        uStatus = 1u;
        break;
    }
    }
    static char ls_acText[14];
    Asura_PrintfToBfr(ls_acText, "Netlink_0x%03x", 14u, true, uStatus);
    return Asura_HashedLocalisedText::GetString(0x6DE15A2E, Asura_GetHashID(ls_acText));
}









// match: 0x017BDC20
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_GUIMenu_MessageBox_Netlink_State::OnPopulate()
{
    const wchar_t *wszText = GetNetlinkText(m_uInitialNetlinkStatus);
    ASURA_ASSERTF(wszText, "Couldn't find netlink text for status %d", m_uInitialNetlinkStatus);
    if (wszText != NULL) {
        if ((GetFlags() & STYLE_ACTIVITY) == 0) {
            Asura_CommandConsole::Printf(L"%s\n Debug Code 0x%03x", wszText, m_uInitialNetlinkStatus);
        } else {
            Asura_CommandConsole::PrintRaw(wszText);
        }
    }
    return true;
}







// match: 0x017BDD50
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Netlink_State::OnUpdate()
{
    if (Asura_NetLinkManager::GetError() == ASURA_NETLINK_ERROR_FAILED_PROMPT_REJECTED) {
        return Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
    }
    if (Sniper2_PlayerProfileLoadAndSave::IsActive()) {
        return Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
    }
    switch (Asura_NetLinkManager::GetStatus()) {
    case ASURA_NETLINK_DISCONNECTED:
    case ASURA_NETLINK_CONNECTED:
        if (!Asura_NetLinkManager::HasError()) {
            if (GetTimeOpened() + 1000 < Asura_Timers::GetMSecsSinceStart()) {
                return Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
            }
        }
        break;
    }
    if (Asura_NetLinkManager::HasError()) {
        m_uInitialNetlinkStatus = Asura_NetLinkManager::GetError();
        SetFlags(2u);
    } else {
        SetFlags(64u);
    }
    return Asura_GUIMenu_MessageBox::RETV_CONTINUE_UPDATING;
}





















// match: 0x017BDEA0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Netlink_State::OnClickOK()
{
    Asura_NetLinkManager::ResetError(false);

    Asura_Lobby_System::ClearErrorCode();

    Sniper2_Game::ClearReasonForDisconnection();

    return Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
}


// match: 0x017BDF10
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_GUIMenu_MessageBox_Netlink_State::OnOpen()
{
}
// match: 0x017BDF50
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_GUIMenu_MessageBox_Netlink_State::ShouldOpen()
{
    if (!Asura_AsyncLoader::IsComplete() ||
        !Asura_GUIMenu_System::GetFocusedMenuHashID() ||
        Asura_GUIMenu_System::IsMenuPageClosingByID(Asura_GUIMenu_System::GetFocusedMenuHashID())) {
        return false;
    }
    m_uInitialNetlinkStatus = Asura_NetLinkManager::GetStatus();
    m_uInitialNetlinkLevel = Asura_NetLinkManager::GetLastTargetLevel();
    if (Asura_NetLinkManager::IsConnecting() || Asura_NetLinkManager::IsDisconnecting()) {
        if (Asura_NetLinkManager::GetTargetLevel() == ASURA_NETLINK_FULL) {
            return true;
        }
        if (Sniper2_FrontEnd_Main::RequestedBasicConnection()) {
            return true;
        }
    }
    if (Asura_NetLinkManager::HasConnectionDropped()) {
        if (m_uInitialNetlinkLevel == 1u) {
            return true;
        }
        if (Sniper2_FrontEnd_Main::RequestedBasicConnection()) {
            return true;
        }
    }
    if (Asura_NetLinkManager::HasConnectionFailed()) {
        if (Asura_NetLinkManager::GetError() != ASURA_NETLINK_ERROR_FAILED_PROMPT_REJECTED) {
            if (Asura_NetLinkManager::GetError() == ASURA_NETLINK_ERROR_FAILED_PARENTAL_CONTROL) {
                return true;
            }
            if (Asura_NetLinkManager::GetError() == ASURA_NETLINK_ERROR_FAILED_NOT_SIGNED_IN || Asura_NetLinkManager::GetError() == ASURA_NETLINK_ERROR_FAILED_GENERIC) {
                if (m_uInitialNetlinkLevel == 1u) {
                    return true;
                }
                if (Sniper2_FrontEnd_Main::RequestedBasicConnection()) {
                    return true;
                }
            }
        }
    }
    return false;
}




























// match: 0x017BE0F0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_GUIMenu_MessageBox_Netlink_Prompt::OnPopulate()
{
    const wchar_t *wszLocalText = NULL;
    if (Asura_HashedLocalisedText::IsValidString(0x6DE15A2E, 0x8E37C1A8)) {
        wszLocalText = Asura_HashedLocalisedText::GetString(0x6DE15A2E, 0x8E37C1A8);
    }



    ASURA_ASSERT(wszLocalText, "Couldn't find net link prompt text");
    if (wszLocalText == NULL) {
        Asura_CommandConsole::PrintRaw(L"Some features of this game are only available if you are signed into PLAYSTATION(R)Network. Do you want to sign-in now?");
    } else {
        Asura_CommandConsole::PrintRaw(wszLocalText);
    }
    return true;
}



// match: 0x017BE200
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Netlink_Prompt::OnUpdate()
{
    return ShouldOpen() ? Asura_GUIMenu_MessageBox::RETV_CONTINUE_UPDATING : Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
}
// match: 0x017BE270
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Netlink_Prompt::OnClickOK()
{
    Asura_NetLinkManager::SetPromptReply(Asura_NetLinkManager::REPLY_YES);
    return Asura_GUIMenu_MessageBox::RETV_CONTINUE_UPDATING;
}
// match: 0x017BE2D0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Netlink_Prompt::OnClickCancel()
{
    Asura_NetLinkManager::SetPromptReply(Asura_NetLinkManager::REPLY_NO);
    return Asura_GUIMenu_MessageBox::RETV_CONTINUE_UPDATING;
}
// match: 0x017BE330
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_GUIMenu_MessageBox_Netlink_Prompt::OnOpen()
{
}
// match: 0x017BE370
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_GUIMenu_MessageBox_Netlink_Prompt::ShouldOpen()
{
    if (Sniper2_Core::GetGamestate() != SNIPER2_GAMESTATE_FRONT_END || Sniper2_FrontEnd::IsLoading()) {
        return false;
    }
    return Asura_NetLinkManager::ShouldShowPrompt();
}

// data: 0x01E6AACC
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Sniper2_GUIMenu_MessageBox_Netlink_State Sniper2_GUIMenu_MessageBox_Netlink_State::s_xNetlinkMsgBox;

// data: 0x01E6AAF4
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Sniper2_GUIMenu_MessageBox_Netlink_Prompt Sniper2_GUIMenu_MessageBox_Netlink_Prompt::s_xNetlinkMsgBox;
