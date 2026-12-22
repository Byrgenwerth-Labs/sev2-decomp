#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Lobby_State.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Game.h"
#include "FileAccess/Asura_AsyncLoader.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Online/Asura_Matchmaking_System.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"

































// match: 0x017BCE50
Sniper2_GUIMenu_MessageBox_Lobby_State::Sniper2_GUIMenu_MessageBox_Lobby_State()
    : Asura_GUIMenu_MessageBox(STYLE_ACTIVITY, PRIORITY_LOW, 0, NULL)
    , m_eInitialLobbyState(ASURA_LOBBY_STATE_INVALID)
    , m_iInitialErrorCode(0)
    , m_uTimeOpened(0)
{
}
// match: 0x017BCFB0
void Sniper2_GUIMenu_MessageBox_Lobby_State::GetNDRText(const wchar_t *&wszText, int iError)
{
    Sniper2_FrontEnd_Lobby::GetNDRText(iError, &wszText);
}
// match: 0x017BD010
bool Sniper2_GUIMenu_MessageBox_Lobby_State::IsStableState(int iState)
{
    ASURA_LOBBY_STATE eState = static_cast<ASURA_LOBBY_STATE>(iState);
    if (eState == ASURA_LOBBY_STATE_POST_GAME) {
        return true;
    }

    return Asura_Lobby_System::IsStableState(&eState);
}

// match: 0x017BD0C0
bool Sniper2_GUIMenu_MessageBox_Lobby_State::IsLeavingLobby()
{
    ASURA_LOBBY_STATE eLobbyState = Asura_Lobby_System::GetState();
    int iErrorCode = Asura_Lobby_System::GetErrorCode();

    if (ShouldOpen()
        && iErrorCode == 27
        && (Asura_Lobby_System::IsStableState(&eLobbyState) || eLobbyState == ASURA_LOBBY_STATE_TERMINATING)) {
        return true;
    }

    if (IsOpen()
        && m_iInitialErrorCode == 27
        && (Asura_Lobby_System::IsStableState(&m_eInitialLobbyState) || m_eInitialLobbyState == ASURA_LOBBY_STATE_TERMINATING)) {
        return true;
    }

    return false;
}


// match: 0x017BD200
bool Sniper2_GUIMenu_MessageBox_Lobby_State::OnPopulate()
{
    const wchar_t *wszText = L"Sniper2_GUIMenu_MessageBox_Lobby_State";

    if (m_iInitialErrorCode != 0 && m_iInitialErrorCode != 27
        && (Asura_Lobby_System::IsStableState(NULL) || Asura_Lobby_System::IsStableState(&m_eInitialLobbyState))) {
        GetNDRText(wszText, m_iInitialErrorCode);
    } else {
        unsigned int uText = 0;
        switch (m_eInitialLobbyState) {
        case ASURA_LOBBY_STATE_INVALID:
        case ASURA_LOBBY_STATE_PRE_GAME:
        case ASURA_LOBBY_STATE_PLAYING_GAME: {







            ASURA_ASSERTF(false, "Invalid lobby state %d", m_eInitialLobbyState);
            break; }

        case ASURA_LOBBY_STATE_CREATING: {
            uText = 0xBB361A30;
            break; }

        case ASURA_LOBBY_STATE_JOINING_WAIT_FOR_PASSWORD:
        case ASURA_LOBBY_STATE_JOINING_PLATFORM_EARLY_INIT:
        case ASURA_LOBBY_STATE_JOINING_WAIT_FOR_CONNECTION:
        case ASURA_LOBBY_STATE_JOINING_PLATFORM_LATE_INIT: {
            uText = 0xF7963C21;
            break; }

        case ASURA_LOBBY_STATE_MIGRATING_DEADHOST:
        case ASURA_LOBBY_STATE_MIGRATING_PREGAME:
        case ASURA_LOBBY_STATE_MIGRATING_TEST: {
            uText = 0x5516F711;
            break; }

        case ASURA_LOBBY_STATE_MIGRATING_GAME: {
            uText = 0x0818D060;
            break; }

        case ASURA_LOBBY_STATE_WAITING_FOR_PLAYERS:
        case ASURA_LOBBY_STATE_REGISTERING:
        case ASURA_LOBBY_STATE_INITIALISING_GAME_CONNECTION:
        case ASURA_LOBBY_STATE_STARTING_GAME: {
            uText = 0x68BF337A;
            break; }

        case ASURA_LOBBY_STATE_ENDING_GAME:
        case ASURA_LOBBY_STATE_POST_GAME:
        case ASURA_LOBBY_STATE_RETURNING_TO_LOBBY: {
            uText = 0x0ECE49F9;
            break; }

        case ASURA_LOBBY_STATE_TERMINATING: {
            uText = 0xA0625407;
            break; }

        default: {


















            ASURA_ASSERTF(false, "Unhandled lobby state %d", m_eInitialLobbyState);
            break; }
        }

        if (uText != 0) {
            const wchar_t *wszTempText = Asura_HashedLocalisedText::GetString(0x33155F, uText);


            ASURA_ASSERTF(wszTempText, "Couldn't get text for lobby state %d", m_eInitialLobbyState);
            if (wszTempText != NULL) {
                wszText = wszTempText;
            }
        }
    }

    if ((GetFlags() & STYLE_ACTIVITY) == 0) {
        Asura_CommandConsole::Printf(L"%s\n Debug Code 0x%03x", wszText, m_iInitialErrorCode);
    } else {
        Asura_CommandConsole::PrintRaw(wszText);
    }

    return true;
}






// match: 0x017BD5D0
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Lobby_State::OnUpdate()
{
    if (ShouldOpen()
        && (m_eInitialLobbyState != Asura_Lobby_System::GetState()
            || m_iInitialErrorCode != Asura_Lobby_System::GetErrorCode())) {
        m_eInitialLobbyState = Asura_Lobby_System::GetState();
        m_iInitialErrorCode = Asura_Lobby_System::GetErrorCode();
        m_uTimeOpened = Asura_Timers::GetMSecsSinceStart();

        if (m_iInitialErrorCode != 0 && m_iInitialErrorCode != 27
            && Asura_Lobby_System::IsStableState(&m_eInitialLobbyState)) {
            SetFlags(BUTTON_CONTINUE);
        } else {
            SetFlags(STYLE_ACTIVITY);
        }
    }

    if (IsStableState(Asura_Lobby_System::GetState()) && Asura_Lobby_System::GetErrorCode() == 0) {
        unsigned int uMinimumTime = (m_iInitialErrorCode == 27) ? 3000 : 500;
        if (m_uTimeOpened + uMinimumTime < Asura_Timers::GetMSecsSinceStart()) {
            return RETV_JUST_CLOSE_MSGBOX;
        }
    }

    return RETV_CONTINUE_UPDATING;
}











// match: 0x017BD740
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Lobby_State::OnClickOK()
{
    if (m_iInitialErrorCode != 0 && m_iInitialErrorCode != 27) {
        Asura_GUIMenu_Menu_Page *pxPage = Asura_GUIMenu_System::GetMenuPageByID(0xE214AF19);
        if (pxPage != NULL && pxPage->GetState() == 0x2000) {
            unsigned int uBackgroundMenuHash = 0xC0D6DF5A;
            pxPage->SetBackMenuHash(uBackgroundMenuHash, 0);
            pxPage->BackOut();
        }
    }

    Asura_Lobby_System::ClearErrorCode();
    Sniper2_Game::ClearReasonForDisconnection();
    return RETV_JUST_CLOSE_MSGBOX;
}








// match: 0x017BD800
bool Sniper2_GUIMenu_MessageBox_Lobby_State::ShouldOpen()
{
    if (Asura_Matchmaking_System::IsActive()) {
        return false;
    }

    if (!Asura_AsyncLoader::IsComplete()
        || Asura_GUIMenu_System::GetFocusedMenuHashID() == 0
        || Asura_GUIMenu_System::IsMenuPageClosingByID(Asura_GUIMenu_System::GetFocusedMenuHashID())) {
        return false;
    }

    if (Asura_NetLinkManager::GetError() != 0) {
        return false;
    }

    ASURA_LOBBY_STATE eLobbyState = Asura_Lobby_System::GetState();
    int iErrorCode = Asura_Lobby_System::GetErrorCode();

    if (iErrorCode == 27 && Asura_Lobby_System::IsInvitationPending()) {
        return false;
    }

    return !(IsStableState(eLobbyState) && iErrorCode == 0);
}










// match: 0x017BD960
void Sniper2_GUIMenu_MessageBox_Lobby_State::OnOpen()
{
    m_eInitialLobbyState = Asura_Lobby_System::GetState();
    m_iInitialErrorCode = Asura_Lobby_System::GetErrorCode();
    m_uTimeOpened = Asura_Timers::GetMSecsSinceStart();

    if (m_iInitialErrorCode != 0 && m_iInitialErrorCode != 27
        && Asura_Lobby_System::IsStableState(&m_eInitialLobbyState)) {
        SetFlags(BUTTON_CONTINUE);
    } else {
        SetFlags(STYLE_ACTIVITY);
    }
}

// data: 0x01E6AA80
Sniper2_GUIMenu_MessageBox_Lobby_State Sniper2_GUIMenu_MessageBox_Lobby_State::s_xLobbyMsgBox;
