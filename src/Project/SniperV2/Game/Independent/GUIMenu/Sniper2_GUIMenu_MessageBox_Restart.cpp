#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Restart.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Debugging/Asura_Assert.h"
#include "Interface/Asura_CommandConsole.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "SpecialFX/PFX/Asura_PFX_Enums.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"

// data: 0x01A3AA40
static float dbg_fOverLoadTimeout = 3.0f;
// data: 0x01A3AA44
static float dbg_fTimeDelay = 1.0f;













// match: 0x017BF230
Sniper2_GUIMenu_MessageBox_Restart::Sniper2_GUIMenu_MessageBox_Restart()
    : Asura_GUIMenu_MessageBox(BUTTON_YESNO, PRIORITY_HIGH, 0, NULL), m_fStartUpDelay(dbg_fTimeDelay), m_fLastServerTime(0.0f) {
}
// match: 0x017BF390
bool Sniper2_GUIMenu_MessageBox_Restart::Open(Sniper2_GUIMenu_MessageBox_Restart_Status eStatus, Sniper2_GameState_Action eAction)
{
    m_eStatus = eStatus;
    m_eAction = eAction;
    m_fStartUpDelay = dbg_fTimeDelay;
    m_fLastServerTime = Asura_Timers::GetServerAbsoluteTime();

    return PARENT::Open(false);
}
// match: 0x017BF420
bool Sniper2_GUIMenu_MessageBox_Restart::OnPopulate()
{
    const wchar_t *wszLocalText = NULL;
    if (m_eStatus == SNIPER2_RESTART_STATUS_RESPONSE) {

        switch (m_eAction) {

        case SNIPER2_GAMESTATE_ACTION_RESTART_CHECKPOINT: {

            if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x589456D)) {

                wszLocalText = Asura_HashedLocalisedText::GetString(0x33155F, 0x589456D);
            }
            break;
        }
        case SNIPER2_GAMESTATE_ACTION_RESTART_LEVEL: {

            if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0xA237157A)) {

                wszLocalText = Asura_HashedLocalisedText::GetString(0x33155F, 0xA237157A);
            }
            break;
        }
        case SNIPER2_GAMESTATE_ACTION_CONTINUE_CAMPAIGN: {

            if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0xDDD1BF53)) {

                wszLocalText = Asura_HashedLocalisedText::GetString(0x33155F, 0xDDD1BF53);
            }
            break;
        }
        default: {
            break;
        }
        }


    } else {

        if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0xA3560DB8)) {

            wszLocalText = Asura_HashedLocalisedText::GetString(0x33155F, 0xA3560DB8);
        }
    }


    ASURA_ASSERT(wszLocalText, "Couldn't find restart text");
    if (wszLocalText == NULL) {

        if (m_eStatus == SNIPER2_RESTART_STATUS_RESPONSE) {

            Asura_CommandConsole::PrintRaw(L"Continue?");

        } else {

            Asura_CommandConsole::PrintRaw(L"Waiting for player...");
        }

    } else {

        Asura_CommandConsole::PrintRaw(wszLocalText);
    }

    return true;
}
// match: 0x017BF650
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Restart::OnUpdate()
{



    if (m_fStartUpDelay > 0.0f) {

        const float fTimePassed = Asura_Timers::GetServerAbsoluteTime() - m_fLastServerTime;

        m_fStartUpDelay -= fTimePassed;

        m_fLastServerTime = Asura_Timers::GetServerAbsoluteTime();
    }


    if (Sniper2_Game::IsRestarting()) {

        return RETV_JUST_CLOSE_MSGBOX;
    }
    return RETV_CONTINUE_UPDATING;
}
// match: 0x017BF740
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Restart::OnClickOK()
{



    if (m_fStartUpDelay > 0.0f) {

        return RETV_CONTINUE_UPDATING;
    }

    if (m_eStatus == SNIPER2_RESTART_STATUS_RESPONSE) {

        Sniper2_Game_Core::SendActionResponseMessage(true, m_eAction);
    }

    return RETV_JUST_CLOSE_MSGBOX;
}
// match: 0x017BF7D0
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Restart::OnClickCancel()
{



    if (m_fStartUpDelay > 0.0f) {

        return RETV_CONTINUE_UPDATING;
    }

    if (m_eStatus == SNIPER2_RESTART_STATUS_RESPONSE)

        Sniper2_Game_Core::SendActionResponseMessage(false, m_eAction);

    else if (m_eStatus == SNIPER2_RESTART_STATUS_WAITINGFORPLAYER)

        Sniper2_Game_Core::SendActionResponseMessage(false, SNIPER2_GAMESTATE_ACTION_WAITING_FOR_OTHER_PLAYER);

    return RETV_JUST_CLOSE_MSGBOX;
}
// match: 0x017BF880
void Sniper2_GUIMenu_MessageBox_Restart::OnOpen()
{

    m_fStartUpDelay = dbg_fTimeDelay;
    m_fLastServerTime = Asura_Timers::GetServerAbsoluteTime();

    if (m_eStatus == SNIPER2_RESTART_STATUS_RESPONSE)

        SetFlags(BUTTON_YESNO);

    else if (m_eStatus == SNIPER2_RESTART_STATUS_WAITINGFORPLAYER) {

        SetFlags(BUTTON_CANCEL);

    } else {

        SetFlags(BUTTON_CONTINUE);
    }
}
// match: 0x017BF930
bool Sniper2_GUIMenu_MessageBox_Restart::ShouldOpen()
{
    return false;
}

// data: 0x01E6ABBC
Sniper2_GUIMenu_MessageBox_Restart Sniper2_GUIMenu_MessageBox_Restart::s_xRestartPromptMsgBox;
