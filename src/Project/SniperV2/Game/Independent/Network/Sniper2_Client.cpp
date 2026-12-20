#include "Network/Sniper2_Client.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_ApplyToEnvironment.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_Trail.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Multiplayer/Sniper2_Multiplayer_GameRules.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Sniper2_Player.h"
#include "Shakes/Asura_Shake_System.h"
#include "SpecialFX/Sniper2_CollisionFX_System.h"
#include "SpecialFX/PFX/Asura_PFX_Enums.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"

// data: 0x01A379C4
static float dbg_fOverLoadTimeout = 3.0f;

// data: 0x01A379C8
static unsigned int g_auFixedStats[4][3] = {
    { 1011, 1012, 1014 },
    { 1004, 1024, 1026 },
    { 1011, 1031, 0 },
    { 1011, 1020, 0 },
};







// match: 0x01678470
bool Sniper2_Client::ApplyDamage(const Sniper2_EntityDamage_ApplyToEnvironment &xDamage)
{
    Asura_Vector_3 xPos;

    Asura_Vector_3 xNorm;
    Asura_Vector_3 xDir;

    xDamage.GetPointOfImpact(xPos);
    xDamage.GetNormal(xNorm);
    xDamage.GetDirection(xDir);
    xDir.Normalise();







    Sniper2_CollisionFX_System::RegisterEffectFromLOSTest(xPos, xDir, xNorm, xDamage.GetCollisionTypeHash(), xDamage.GetMaterialResponseHash(), xDamage.GetParentGuid(), -1);

    if (xDamage.GetShakeHash()) {

        Asura_Shake_System::StartShake(xDamage.GetShakeHash(), xPos);
    }
    return true;
}

// match: 0x01678700
void Sniper2_Client::MessageHandler(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {


    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENVIRONMENT:
    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENVIRONMENT_COMPRESSED: {
        Sniper2_EntityDamage_ApplyToEnvironment xDamage;
        Sniper2_Message_EntityDamage_ApplyToEnvironment::Receive(xDamage, pxMessage->GetData());
        Sniper2_Client::ApplyDamage(xDamage);
        break;
    }

    case SNIPER2_MSGID_START_MATCH: {
        Sniper2_Msg_StartGame xStartGameMessage;
        ASURA_ASSERT(pxMessage->GetData(), "Game Start Time not sent with start match message, game time will be out of sync with server!");



        if (pxMessage->GetData()) {

            xStartGameMessage = *static_cast<const Sniper2_Msg_StartGame *>(pxMessage->GetData());

        } else {

            xStartGameMessage.m_fGameStartTime = Asura_Timers::GetServerAbsoluteTime();
            xStartGameMessage.m_uTeamOnePoints = 0;
            xStartGameMessage.m_uTeamTwoPoints = 0;
        }


        Sniper2_Game_Core::SetGameStartTime(xStartGameMessage.m_fGameStartTime);


        Sniper2_Multiplayer_Game::IncreaseTeamPoints(Sniper2_Settings::SNIPER2_TEAM_ONE, xStartGameMessage.m_uTeamOnePoints);
        Sniper2_Multiplayer_Game::IncreaseTeamPoints(Sniper2_Settings::SNIPER2_TEAM_TWO, xStartGameMessage.m_uTeamTwoPoints);

        break;
    }

    case SNIPER2_MSGID_END_LEVEL: {

        const Sniper2_Message_EndLevel *pxMsgData = static_cast<const Sniper2_Message_EndLevel *>(pxMessage->GetData());

        if (Sniper2_Settings::IsMultiPlayer()) {

            unsigned int uEndGameState = pxMsgData->GetEndGameState();
            Sniper2_Multiplayer_Game::SetEndGameState(uEndGameState);
        }

        Sniper2_Game_Core::SetGameEndTime(pxMessage->GetSentTime());
        Sniper2_Settings::SetIsGameEnding(true);
        Sniper2_Game::SetEndGameReason(pxMsgData);

        break;
    }

    case SNIPER2_MSGID_FORCE_SCOPED: {

        ASURA_ASSERT(false, "Deprecated message - SNIPER2_MSGID_FORCE_SCOPED. Please delete.");
        break;
    }

    case SNIPER2_MSGID_FORCE_UNSCOPED: {

        ASURA_ASSERT(false, "Deprecated message - SNIPER2_MSGID_FORCE_UNSCOPED. Please delete.");
        break;
    }

    case SNIPER2_MSGID_SYNCHRONISED_BULLETCAM: {

        Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
        if (pxPlayer) {

            pxPlayer->HandleMessage(pxMessage);
        }
        break;
    }

    case SNIPER2_MSGID_ENTITYDAMAGE_TRAIL:
    case SNIPER2_MSGID_ENTITYDAMAGE_TRAIL_COMPRESSED: {

        Sniper2_BulletTrail_Data xData;
        Sniper2_EntityDamage_Message_Trail::Receive(xData, pxMessage->GetData());


        Sniper2_BulletTrail_Manager::AddNewTrail(xData.m_xDirection, xData.m_axPos, xData.m_uPoints, xData.m_uRicochet, xData.m_uPFXHash, xData.m_uRicochetPFXHash);
        break;
    }

    case SNIPER2_MSGID_SAVECHECKPOINT: {

        Sniper2_Game_Core::RequestCheckPointSave();
        break;
    }

    default: {

        ASURA_ASSERTF(false, "Message %s not handled by client.", Asura_Network::GetMsgIDDesc(pxMessage->GetMsgID()));
    }
    }

}
