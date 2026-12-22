#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Game.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Confirm.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Restart.h"
#include "Interface/Asura_CommandConsole.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Network/Online/Asura_Lobby.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"

// data: 0x01A0FA40
static const float fSNIPER2_TIMER_EMPTY_GAME = 2.0f;















// match: 0x017BBB20
Sniper2_GUIMenu_MessageBox_Game::Sniper2_GUIMenu_MessageBox_Game()
    : Asura_GUIMenu_MessageBox(STYLE_ACTIVITY, PRIORITY_HIGH, 0, NULL)
{
}

// match: 0x017BBC60
bool Sniper2_GUIMenu_MessageBox_Game::OnPopulate()
{
    if (IsEmptyGame()) {
        const wchar_t *wszLocalText = NULL;
        if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x454262A2)) {
            wszLocalText = Asura_HashedLocalisedText::GetString(0x33155F, 0x454262A2);
        }




        ASURA_ASSERT(wszLocalText, "Couldn't find empty game error text");
        if (wszLocalText == NULL) {
            Asura_CommandConsole::PrintRaw(L"Not enough players to play the game");
        } else {
            Asura_CommandConsole::PrintRaw(wszLocalText);
        }
    } else if (IsSyncing()) {
        const wchar_t *wszLocalText = NULL;
        if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0xF8F02AD2)) {
            wszLocalText = Asura_HashedLocalisedText::GetString(0x33155F, 0xF8F02AD2);
        }









        ASURA_ASSERT(wszLocalText, "Couldn't find syncing text");
        if (wszLocalText == NULL) {
            Asura_CommandConsole::PrintRaw(L"Syncing...");
        } else {
            Asura_CommandConsole::PrintRaw(wszLocalText);
        }
    } else if (IsEmptyLobby()) {
        const wchar_t *wszLocalText = NULL;
        if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x655F1E18)) {
            wszLocalText = Asura_HashedLocalisedText::GetString(0x33155F, 0x655F1E18);
        }








        ASURA_ASSERT(wszLocalText, "Couldn't find empty lobby error text");
        if (wszLocalText == NULL) {
            Asura_CommandConsole::PrintRaw(L"Your partner has left the game");
        } else {
            Asura_CommandConsole::PrintRaw(wszLocalText);
        }
    }

    return true;
}

// match: 0x017BBF60
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Game::OnUpdate()
{
    m_fMessageTimer += Asura_Timers::GetFrameTime();

    if (IsEmptyGame()) {
        if (m_fMessageTimer >= fSNIPER2_TIMER_EMPTY_GAME) {
            return OnClickOK();
        } else {
            return RETV_CONTINUE_UPDATING;
        }
    }

    if (IsEmptyLobby()) {
        return RETV_CONTINUE_UPDATING;
    }

    if (Sniper2_Game::GetState() == SNIPER2_GAMESTATE_PLAYING) {
        return RETV_JUST_CLOSE_MSGBOX;
    }

    return RETV_CONTINUE_UPDATING;
}

// match: 0x017BC040
bool Sniper2_GUIMenu_MessageBox_Game::ShouldOpen()
{
    if (Sniper2_Game::GetPendingState() != SNIPER2_GAMESTATE_TERMINATED) {
        if (IsEmptyGame()) {
            return true;
        }
        if (IsSyncing()) {
            return true;
        }
        if (IsEmptyLobby()) {
            return true;
        }
    }

    return false;
}

// match: 0x017BC120
void Sniper2_GUIMenu_MessageBox_Game::OnOpen()
{
    m_fMessageTimer = 0.0f;
    Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().Close();
    Sniper2_GUIMenu_MessageBox_Restart::GetInstance().Close();

    if (IsEmptyGame()) {
        SetFlags(STYLE_ACTIVITY);
        return;
    }
    if (IsSyncing()) {
        SetFlags(STYLE_ACTIVITY);
        return;
    }
    if (IsEmptyLobby()) {
        SetFlags(BUTTON_CONTINUE);
    }
}

// match: 0x017BC200
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Game::OnClickOK()
{
    if (IsEmptyGame()) {
        if (Asura_Lobby_System::GetErrorCode() == 27) {
            Asura_Lobby_System::ClearErrorCode();
        }
        Sniper2_Game::Terminate(0);
    } else if (IsEmptyLobby()) {
        Sniper2_Multiplayer_Game::SetEndGameState(7);
    }

    return RETV_JUST_CLOSE_MSGBOX;
}

// match: 0x017BC2A0
bool Sniper2_GUIMenu_MessageBox_Game::IsEmptyGame()
{
    if (Sniper2_Settings::IsMultiPlayer()
        && Sniper2_Game::GetState() == SNIPER2_GAMESTATE_FINISHINGPLAYING
        && Sniper2_Multiplayer_Game::GetEndGameState() == 3) {
        return true;
    }

    return false;
}

// match: 0x017BC320
bool Sniper2_GUIMenu_MessageBox_Game::IsSyncing()
{
    if (Sniper2_Settings::IsMultiPlayer()
        && Sniper2_Game_Core::HasGameStarted()
        && (Sniper2_Game::GetState() == SNIPER2_GAMESTATE_JOINING
            || Sniper2_Game::GetState() == SNIPER2_GAMESTATE_WAITFORCLIENTS
            || Sniper2_Game::GetState() == SNIPER2_GAMESTATE_FINISHINGINITIALISATION)) {
        return true;
    }

    return false;
}

// match: 0x017BC3B0
bool Sniper2_GUIMenu_MessageBox_Game::IsEmptyLobby()
{
    return Sniper2_Settings::IsMultiPlayer()
        && Sniper2_Game::GetState() == SNIPER2_GAMESTATE_FINISHINGPLAYING
        && Sniper2_Multiplayer_Game::GetEndGameState() != 3
        && Sniper2_Multiplayer_Game::GetEndGameState() != 7
        && Sniper2_Multiplayer_Game::CheckOtherPlayerLeftLobby();
}

// data: 0x01E6AA40
Sniper2_GUIMenu_MessageBox_Game Sniper2_GUIMenu_MessageBox_Game::s_xGameMsgBox;
