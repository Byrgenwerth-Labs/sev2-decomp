





#include "Network/Sniper2_Server.h"

#include "Actor/Sniper2_Actor_TaggingSystem.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_RequestRadial.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Trap/Sniper2_ServerEntity_Trap.h"
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Stats.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "Entity/Spawners/Asura_ClientEntity_StartPoint.h"
#include "Entity/Spawners/Asura_ServerEntity_StartPoint.h"
#include "Entity/Triggers/Sniper2_ServerEntity_InteractionTrigger.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Restart.h"
#include "Mesh/Asura_Env.h"
#include "Mesh/Asura_Env_System.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Multiplayer/Sniper2_Multiplayer_GameRules.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Sniper2_Guid.h"
#include "Network/Sniper2_Message_Data.h"
#include "Network/Sniper2_Player.h"
#include "Network/Sniper2_Stats.h"
#include "Teleport/Asura_Teleport_System.h"

// data: 0x01A37D30
static unsigned int g_auFixedStats[4][3] = {{SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_HIGHEST_SCORE_SNIPER_SHOT, SNIPER2_STATID_LONGEST_DISTANCE_SNIPER_SHOT}, {SNIPER2_STATID_KILLS, SNIPER2_STATID_WAVES_COMPLETED, SNIPER2_STATID_PLAYER_REVIVALS}, {SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_PARTS_COLLECTED, SNIPER2_STATID_INVALID}, {SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_TAGGED_KILLS, SNIPER2_STATID_INVALID}};
// data: 0x01A37D60
static float dbg_fAllClientsInitialisedDelayTime = 1.0f;

// data: 0x01E66EE0
bool Sniper2_Server::s_bClientsInitialised = false;
// data: 0x01E66EE1
bool Sniper2_Server::s_bInfiltrator = false;
// data: 0x01E66F10
Asura_LinkList<Sniper2_Server::AwaitingInitialisationData *> Sniper2_Server::s_xClientsInitialising;
// data: 0x01E66F1C
float Sniper2_Server::s_fAllClientsInitialisedDelay = dbg_fAllClientsInitialisedDelayTime;

// match: 0x01687130
void Sniper2_Server::OnGameCoreInitialise()
{
    Asura_Entity_System::SetProjectDeliverMessageToServerEntityFunction(Sniper2_Server::Sniper2_DeliverMessageToServerEntityCallback);
}
// match: 0x016871C0
void Sniper2_Server::OnGameCoreShutdown()
{

    while (s_xClientsInitialising.Size()) {

        Asura_ListElt<AwaitingInitialisationData *> *pxFirstElement = s_xClientsInitialising.Front();
        if (pxFirstElement->Data() != NULL) delete pxFirstElement->Data();
        s_xClientsInitialising.Remove(pxFirstElement);
    }
}
// match: 0x01687270
void Sniper2_Server::MessageHandler(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {


    default: {
        ASURA_ASSERTF(false, "Message %s not handled by server.", Asura_Network::GetMsgIDDesc(pxMessage->GetMsgID()));
        break;
    }


    case ASURA_MSG_PLAYERCONNECTED:
        ProcessPlayerConnectedMessage(pxMessage);
        break;



    case ASURA_MSG_PLAYERDISCONNECTED:
        ProcessPlayerDisconnectedMessage(pxMessage);
        break;



    case SNIPER2_MSGID_LOADOUT_CONFIRM: {
        const unsigned int uPlayerGuid = pxMessage->GetFromGuid();

        CreatePlayerInfo(uPlayerGuid);

        Asura_Chunk_Memory_Stream xStream(pxMessage->GetDataSize(), pxMessage->GetData());
        ProcessLoadoutConfirmationMessage(xStream);
        break;
    }


    case SNIPER2_MSGID_CREATEPLAYERACTOR:
        ProcessPlayerActorCreateMessage(pxMessage);
        break;




    case SNIPER2_MSGID_FORCE_UNSCOPED:
    case SNIPER2_MSGID_FORCE_SCOPED:
        Asura_Network::Forward(pxMessage, ASURA_GUID_ALL_CLIENTMACHINES, pxMessage->GetFromGuid(), true, true);
        break;



    case SNIPER2_MSGID_FORCE_CROUCH: {
        Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
        if (pxPlayer != NULL) {

            Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(pxPlayer->GetPuppetGuid());
            if (pxClient != NULL) {

                if (pxClient->IsCrouching()) {

                    pxClient->SetStance(SNIPER2_STAND, false);
                }
                else {

                    pxClient->SetStance(SNIPER2_CROUCH, false);
                }
            }
        }
        break;
    }

    case SNIPER2_MSGID_FORCE_PRONE: {
        Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
        if (pxPlayer != NULL) {

            Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(pxPlayer->GetPuppetGuid());
            if (pxClient != NULL) {

                if (!pxClient->IsProned()) {

                    pxClient->SetStance(SNIPER2_PRONE, false);
                }
                else {

                    pxClient->SetStance(SNIPER2_STAND, false);
                }
            }
        }
        break;
    }


    case SNIPER2_MSGID_SAVECHECKPOINT:
        Asura_Network::Forward(pxMessage, ASURA_GUID_ALL_CLIENTMACHINES, pxMessage->GetFromGuid(), true, true);
        break;



    case SNIPER2_MSGID_RETURN_TO_CHECKPOINT:
        if (Sniper2_Game_Core::DoesCheckPointSaveExist()) {

            Sniper2_Game_Core::RequestCheckPointLoad();
        }
        else {

            Sniper2_Core::RestartLevel();
        }
        break;



    case SNIPER2_MSGID_FORCE_STATE: {
        const Sniper2_Message_ForceState *pxData = static_cast<const Sniper2_Message_ForceState *>(pxMessage->GetData());
        if (pxData != NULL && pxData->IsInstantTransition()) {





            Asura_Hashed_List_It<Sniper2_ServerEntity_PlayerInfo> xPlayers(Sniper2_ServerEntity_PlayerInfo::GetList(), true);
            while (!xPlayers.Done()) {

                Sniper2_ServerEntity_PlayerInfo *pxCurrent = xPlayers.GetCurrent();
                if (pxCurrent != NULL && pxCurrent->GetPuppetGuid()) {

                    Asura_Network::Forward(pxMessage, pxCurrent->GetPuppetGuid(), pxCurrent->GetGuid(), true, true);
                }
                xPlayers.Next();
            }
        }
        else {

            Asura_Network::Forward(pxMessage, ASURA_GUID_ALL_PLAYERS, ASURA_GUID_SERVER, true, true);
        }

        break;
    }


    case SNIPER2_MSGID_TAGGED: {
        const Sniper2_Message_Tag_Complete *pxData = static_cast<const Sniper2_Message_Tag_Complete *>(pxMessage->GetData());

        if (pxData != NULL) {

            Sniper2_ServerEntity_PhysicalObject *pxPhysObj = Sniper2_ServerEntity_PhysicalObject::FindEntity(pxData->GetTagGuid());

            if (pxPhysObj != NULL && !pxData->IsEnvironmentTag()) {

                pxPhysObj->HandleMessage(pxMessage);
            }

            Asura_Network::Forward(pxMessage, ASURA_GUID_ALL_PLAYERS, ASURA_GUID_SERVER, true, true);
        }

        break;
    }




    case SNIPER2_MSGID_END_LEVEL:
        Sniper2_Multiplayer_Game::SetEndGameMessageSent();
        Asura_Network::Forward(pxMessage, ASURA_GUID_ALL_CLIENTMACHINES, pxMessage->GetFromGuid(), true, true);
        break;



    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENVIRONMENT:
    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENVIRONMENT_COMPRESSED:
        Asura_Network::Forward(pxMessage, ASURA_GUID_ALL_CLIENTMACHINES, pxMessage->GetFromGuid(), true, true);
        break;



    case SNIPER2_MSGID_REQUEST_TUTORIAL_PROMPT:
    case SNIPER2_MSGID_REMOVE_TUTORIAL_PROMPT:
        Asura_Network::Forward(pxMessage, ASURA_GUID_ALL_PLAYERS, ASURA_GUID_SERVER, true, true);
        break;



    case SNIPER2_MSGID_ACTION_QUERY: {
        const Sniper2_Message_ActionQuery *pxActionQueryData = static_cast<const Sniper2_Message_ActionQuery *>(pxMessage->GetData());
        bool bRestartFromCheckpoint = false;
        if (pxActionQueryData != NULL) {


            Sniper2_GameState_Action eAction = static_cast<Sniper2_GameState_Action>(pxActionQueryData->m_ucAction);
            switch (eAction) {




            case SNIPER2_GAMESTATE_ACTION_RESTART_LEVEL:
            case SNIPER2_GAMESTATE_ACTION_RESTART_CHECKPOINT:
                bRestartFromCheckpoint = eAction == SNIPER2_GAMESTATE_ACTION_RESTART_CHECKPOINT;

                if (pxMessage->GetFromGuid() == Sniper2_Game_Core::GetPlayerGuid()) {

                    Sniper2_Game::Restart(bRestartFromCheckpoint);
                }
                else {

                    Sniper2_GUIMenu_MessageBox_Restart::GetInstance().Open(SNIPER2_RESTART_STATUS_RESPONSE, eAction);
                }

                break;



            case SNIPER2_GAMESTATE_ACTION_CONTINUE_CAMPAIGN:
                if (pxMessage->GetFromGuid() == Sniper2_Game_Core::GetPlayerGuid()) {

                    Sniper2_Game::ContinueToNextLevel();
                }
                else {

                    Sniper2_GUIMenu_MessageBox_Restart::GetInstance().Open(SNIPER2_RESTART_STATUS_RESPONSE, eAction);
                }
            default:;
            }
        }





        break;
    }


    case SNIPER2_MSGID_ACTION_RESPONSE: {
        const Sniper2_Message_ActionResponse *pxActionResponseData = static_cast<const Sniper2_Message_ActionResponse *>(pxMessage->GetData());
        bool bOK = false;
        bool bIsRestartFromCheckpoint = false;
        bool bIsContinueToNextLevel = false;
        if (pxActionResponseData != NULL) {

            bOK = pxActionResponseData->m_bOK;
            bIsRestartFromCheckpoint = pxActionResponseData->m_ucAction == SNIPER2_GAMESTATE_ACTION_RESTART_CHECKPOINT;
            bIsContinueToNextLevel = pxActionResponseData->m_ucAction == SNIPER2_GAMESTATE_ACTION_CONTINUE_CAMPAIGN;
        }
        if (bOK) {

            if (bIsContinueToNextLevel) {

                SendRotateMapMessage();
            }
            else



            if (Sniper2_ServerEntity_PlayerInfo::GetActionRequstFromGuid() != pxMessage->From) {

                Sniper2_Game::Restart(bIsRestartFromCheckpoint);
            }
        }

        else {

            unsigned int uGuidToSendTo = ASURA_GUID_UNREGISTERED;
            if (Sniper2_Game_Core::GetPlayerGuid() == pxMessage->GetFromGuid()) {

                uGuidToSendTo = Sniper2_Game_Core::FindOtherPlayerGuid();
            }
            else {

                uGuidToSendTo = Sniper2_Game_Core::GetPlayerGuid();
            }

            Asura_Network::Forward(pxMessage, uGuidToSendTo, ASURA_GUID_SERVER, true, true);
        }


        Sniper2_ServerEntity_PlayerInfo::RestActionRequest();
        break;
    }



    case SNIPER2_MSGID_ENTITYDAMAGE_REQUEST_RADIAL:
    case SNIPER2_MSGID_ENTITYDAMAGE_REQUEST_RADIAL_COMPRESSED: {
        Sniper2_EntityDamage_RequestRadial xDamage;
        Sniper2_Message_EntityDamage_RequestRadial::Receive(xDamage, pxMessage->GetData());
        xDamage.Apply();
        break;
    }


    case SNIPER2_MSGID_PAUSED:
    case SNIPER2_MSGID_UNPAUSED:
        ProcessPlayerPausedMessage(pxMessage);
        break;



    case SNIPER2_MSGID_INCOMING_WAVE_DESCRIPTION:
        Asura_Network::Forward(pxMessage, ASURA_GUID_ALL_PLAYERS, ASURA_GUID_SERVER, true, true);
        break;



    case SNIPER2_MSGID_DISPLAY_ROUND_STATS:
        Asura_Network::Forward(pxMessage, ASURA_GUID_ALL_PLAYERS, ASURA_GUID_SERVER, true, true);
        break;



    case SNIPER2_MSGID_SYNCHRONISED_BULLETCAM:
        Asura_Network::Forward(pxMessage, ASURA_GUID_OTHER_PLAYERS_CLIENTMACHINES, pxMessage->From, true, true);
        break;



    case SNIPER2_MSGID_ENTITYDAMAGE_TRAIL:
    case SNIPER2_MSGID_ENTITYDAMAGE_TRAIL_COMPRESSED:
        Asura_Network::Forward(pxMessage, ASURA_GUID_CLIENT, pxMessage->GetFromGuid(), false, true);
    }


}
// match: 0x01687E20
void Sniper2_Server::ClientCreateMessagesSent(unsigned int uClientGuid)
{
    Asura_ListElt<AwaitingInitialisationData *> *pxElement = s_xClientsInitialising.Front();
    while (pxElement != NULL) {

        AwaitingInitialisationData *pxData = pxElement->Data();
        if (pxData->m_uClientGuid == uClientGuid) {

            ASURA_ASSERT(pxData->m_eState == AwaitingInitialisationData::STARTED, "Unexpected state to be finishing sending create messages.");

            if (Sniper2_Game_Core::GetPlayerGuid() == uClientGuid) {

                pxData->m_eState = AwaitingInitialisationData::COMPLETED;
                s_fAllClientsInitialisedDelay = Sniper2_Settings::GetExternalNetworkActive() ? dbg_fAllClientsInitialisedDelayTime : 0.0f;
            }
            else {

                pxData->m_eState = AwaitingInitialisationData::CREATING;
            }

            CreatePlayerActor(uClientGuid);
            return;
        }

        pxElement = pxElement->Next();
    }

    ASURA_ASSERTF(( s_xClientsInitialising.Size() == 0), "Failed to find initialisation data for client %d, have they left already?", uClientGuid);
}
// match: 0x01688020
bool Sniper2_Server::AnyClientsWaiting()
{
    if (!s_xClientsInitialising.Size()) {

        return false;
    }

    return !s_bClientsInitialised;
}
// match: 0x01688090
void Sniper2_Server::BeginClientInitialisation()
{
    s_bClientsInitialised = true;






    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby != NULL) {

        for (unsigned int uIndex = 0; uIndex < pxLobby->GetNumPlayers(); uIndex++) {

            const Asura_Lobby_Player *pxPlayer = Asura_Lobby_System::GetPlayerByIndex(uIndex);
            if (pxPlayer != NULL && pxPlayer->GetHasClientGuid()) {

                AddClientForInitialisation(pxPlayer->GetClientGuid());
                s_bClientsInitialised = false;
            }
        }
    }


    if (s_bClientsInitialised) {

        const Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
        if (pxPlayer != NULL) {

            AddClientForInitialisation(pxPlayer->GetGuid());
            s_bClientsInitialised = false;
        }
    }

    ASURA_ASSERT(!s_bClientsInitialised, "Could not find any players to add to the initialisation list!");

    s_bClientsInitialised = false;
}
// match: 0x01688220
void Sniper2_Server::UpdateClientInitialisation()
{
    if (!s_xClientsInitialising.Size())

        return;


    bool bAllWaitingToContinue = true;

    Asura_ListElt<AwaitingInitialisationData *> *pxElement = s_xClientsInitialising.Front();
    while (pxElement != NULL) {

        AwaitingInitialisationData *pxData = pxElement->Data();
        pxElement = pxElement->Next();

        if (pxData->m_eState == AwaitingInitialisationData::WAITING) {

            if (Sniper2_ServerEntity_PlayerInfo::FindEntity(pxData->m_uClientGuid)) {

                SetupClientForInitialisation(pxData->m_uClientGuid);
            }
        }

        bAllWaitingToContinue &= pxData->m_eState == AwaitingInitialisationData::COMPLETED;
    }

    if (bAllWaitingToContinue) {

        s_fAllClientsInitialisedDelay -= Asura_Timers::GetFrameTime();
    }

    if (bAllWaitingToContinue && s_fAllClientsInitialisedDelay <= 0.0f) {

        s_bClientsInitialised = true;


        if (Sniper2_Game_Core::GetGameStartTime() == 0.0f) {

            Sniper2_Game_Core::SetGameStartTime(Asura_Timers::GetServerAbsoluteTime());
        }


        pxElement = s_xClientsInitialising.Front();
        while (pxElement != NULL) {

            Asura_ListElt<AwaitingInitialisationData *> *pxCurrentElement = pxElement;
            pxElement = pxElement->Next();

            AwaitingInitialisationData *pxData = pxCurrentElement->Data();
            if (pxData->m_eState == AwaitingInitialisationData::COMPLETED) {


                SendStartMultiplayerMatchMessage(pxData->m_uClientGuid);



                Asura_Network::RemoveClientFromIgnoreNetMsgUpdatesList(pxData->m_uClientGuid);



                s_xClientsInitialising.Remove(pxCurrentElement);
                delete pxData;
            }
        }
    }
}
// match: 0x01688420
void Sniper2_Server::ClearInitialisationData()
{
    if (Asura_Network::IsServer()) {


        Asura_ListElt<AwaitingInitialisationData *> *pxElement = s_xClientsInitialising.Front();
        while (pxElement != NULL) {

            Asura_ListElt<AwaitingInitialisationData *> *pxCurrentElement = pxElement;
            pxElement = pxElement->Next();

            AwaitingInitialisationData *pxInitialisationData = pxCurrentElement->Data();
            if (pxInitialisationData != NULL) {

                s_xClientsInitialising.Remove(pxCurrentElement);
                delete pxInitialisationData;
                pxInitialisationData = NULL;
            }
        }
    }
}
// match: 0x016884F0
void Sniper2_Server::SendStartMultiplayerMatchMessage(unsigned int uClientGuid)
{
    ASURA_ASSERT(Asura_Network::IsServer(), "Only the server can send a start multiplayer match message");
    if (Asura_Network::IsServer()) {

        Sniper2_Msg_StartGame xStartGameMessage;
        xStartGameMessage.m_fGameStartTime = Sniper2_Game_Core::GetGameStartTime();
        xStartGameMessage.m_uTeamOnePoints = Sniper2_Multiplayer_Game::GetTeamPoints(Sniper2_Settings::SNIPER2_TEAM_ONE);
        xStartGameMessage.m_uTeamTwoPoints = Sniper2_Multiplayer_Game::GetTeamPoints(Sniper2_Settings::SNIPER2_TEAM_TWO);

        Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_START_MATCH, sizeof(xStartGameMessage), 0, &xStartGameMessage);
        if (pxMessage != NULL) {

            pxMessage->SetToGuid(uClientGuid);
            pxMessage->SetFromGuid(ASURA_GUID_SERVER);
            pxMessage->UseGuaranteedDelivery();

            Asura_Network::Send(pxMessage, true, true);
        }
    }
}
// match: 0x01688680
void Sniper2_Server::SendRestartMessage()
{
    ASURA_ASSERT(Asura_Network::IsServer(), "Only the server can send a restart message");
    if (Asura_Network::IsServer()) {

        Asura_Message *pxMessage = NULL;
        if (Sniper2_Game::IsRestartFromCheckpoint()) {

            pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_RESTART_FROM_CHECKPOINT, 0, 0, NULL);
        }
        else {

            pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_RESTART_LEVEL, 0, 0, NULL);
        }
        if (pxMessage != NULL) {

            pxMessage->SetToGuid(ASURA_GUID_ALL_PLAYERS);
            pxMessage->SetFromGuid(ASURA_GUID_SERVER);
            pxMessage->UseGuaranteedDelivery();

            Asura_Network::Send(pxMessage, true, true);
        }
    }
}
// match: 0x016887D0
void Sniper2_Server::SendRotateMapMessage()
{
    ASURA_ASSERT(Asura_Network::IsServer(), "Only the server can send a rotate map message");
    if (Asura_Network::IsServer()) {


        Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_ROTATE_MAP, 0, 0, NULL);
        if (pxMessage != NULL) {

            pxMessage->SetToGuid(ASURA_GUID_ALL_PLAYERS);
            pxMessage->SetFromGuid(ASURA_GUID_SERVER);
            pxMessage->UseGuaranteedDelivery();

            Asura_Network::Send(pxMessage, true, true);
        }
    }
}
// match: 0x016888E0
bool Sniper2_Server::Sniper2_DeliverMessageToServerEntityCallback(const Asura_Message *pxMessage)
{
    if (pxMessage != NULL) {

        switch (pxMessage->GetToGuid()) {




        case SNIPER2_GUID_INTERACTION_TRIGGER_MESSAGE_HANDLER: {
            const Sniper2_ServerEntity_InteractionTrigger *pxTrigger = Sniper2_ServerEntity_InteractionTrigger::FindEntity(pxMessage->GetFromGuid());
            if (pxTrigger != NULL) {


                Asura_Entity_Server *pxEntity = Asura_Entity_Server::FindEntity(pxTrigger->GetTriggeringEntity(), true);
                if (pxEntity != NULL) {

                    return pxEntity->HandleMessage(pxMessage);
                }
            }
        }
        }
    }





    return false;
}
// match: 0x01688A30
bool Sniper2_Server::ProcessPlayerConnectedMessage(const Asura_Message *pxMessage)
{
    if (!Asura_Network::IsServer()) {

        ASURA_ASSERT(false, "Should only be called on servers.");
        return false;
    }

    const Sniper2_MsgData_PlayerConnected *pxData = static_cast<const Sniper2_MsgData_PlayerConnected *>(pxMessage->GetData());
    ASURA_ASSERT(pxData, "Couldn't get data for player connected message.");

    if (pxData != NULL && Sniper2_Game_Core::GetPlayerGuid() != pxData->PlayerGuid) {

        Asura_ListElt<AwaitingInitialisationData *> *pxElement = s_xClientsInitialising.Front();
        while (pxElement != NULL) {

            AwaitingInitialisationData *pxInitData = pxElement->Data();
            if (pxInitData->m_uClientGuid == pxData->PlayerGuid) {


                ASURA_ASSERT(pxInitData->m_eState == AwaitingInitialisationData::CREATING, "Unexpected state while processing connected messages.");
                pxInitData->m_eState = AwaitingInitialisationData::COMPLETED;

                s_fAllClientsInitialisedDelay = Sniper2_Settings::GetExternalNetworkActive() ? dbg_fAllClientsInitialisedDelayTime : 0.0f;
            }

            pxElement = pxElement->Next();
        }
    }

    if (Sniper2_Game::IsInGame()) {




        for (Asura_Hashed_List_It<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);
             !xIt.Done(); xIt.Next()) {

            Sniper2_ServerEntity_PlayerInfo *pxCurrent = xIt.GetCurrent();
            if (pxCurrent != NULL) {

                pxCurrent->GetStats().Reset();
            }
        }
    }



    for (unsigned int u = 0; u < Asura_Network::GetNumberOfPlayers(); u++) {

        Asura_Teleport_System::RegisterPlayerGuid(u, Asura_Network::GetPlayerGuid(u));
    }


    return true;
}
// match: 0x01688D80
bool Sniper2_Server::ProcessPlayerDisconnectedMessage(const Asura_Message *pxMessage)
{
    if (!Asura_Network::IsServer()) {

        ASURA_ASSERT(false, "Should only be called on servers.");
        return false;
    }

    const Asura_MsgData_PlayerDisconnected *pxData = static_cast<const Asura_MsgData_PlayerDisconnected *>(pxMessage->GetData());
    ASURA_ASSERT(pxData, "Couldn't get Data for Player Disconnected message");
    if (pxData != NULL) {

        Asura_Message *pxNewMsg = Asura_Network::CreateMessage(ASURA_MSG_DESTRUCT, 0, 0, NULL);
        ASURA_ASSERT(pxNewMsg, "Couldn't create Destruct message");
        if (pxNewMsg != NULL) {

            pxNewMsg->To = pxData->PlayerGuid;
            pxNewMsg->From = ASURA_GUID_SERVER;
            pxNewMsg->UseGuaranteedDelivery();

            Asura_Network::Send(pxNewMsg, true, true);
        }

        Asura_ListElt<AwaitingInitialisationData *> *pxELT = s_xClientsInitialising.FindByGuidPtrT(pxData->PlayerGuid);
        AwaitingInitialisationData *pxInitialisationData = pxELT != NULL ? pxELT->Data() : NULL;
        if (pxInitialisationData != NULL) {

            s_xClientsInitialising.Remove(pxInitialisationData);
            delete pxInitialisationData;
            pxInitialisationData = NULL;
        }
    }

    return true;
}
// match: 0x01689040
bool Sniper2_Server::ProcessLoadoutConfirmationMessage(Asura_Chunk_Memory_Stream &xStream)
{
    if (!Asura_Network::IsServer()) {

        ASURA_ASSERT(false, "Sniper2_Server::ProcessLoadoutConfirmationMessage() - Should only be called on servers");
        return false;
    }


    unsigned int uPlayerGuid = ASURA_GUID_UNREGISTERED;
    xStream >> uPlayerGuid;

    Sniper2_ServerEntity_PlayerInfo *pxInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(uPlayerGuid);
    if (pxInfo == NULL) {

        ASURA_ASSERTF(false, "Couldn't find server entity player info for player %d", uPlayerGuid);
        return false;
    }


    Sniper2_ActorLoadout xLoudout;
    unsigned int uOverrideHash = 0;


    xStream >> uOverrideHash;
    xLoudout.SetLoadoutBP(uOverrideHash);


    xStream >> uOverrideHash;
    xLoudout.SetRifleOverrideBP(uOverrideHash);


    xStream >> uOverrideHash;
    xLoudout.SetPistolOverrideBP(uOverrideHash);


    xStream >> uOverrideHash;
    xLoudout.SetSMGOverrideBP(uOverrideHash);


    xStream >> uOverrideHash;
    xLoudout.SetBinoculars(uOverrideHash);


    xStream >> uOverrideHash;
    xLoudout.SetRocks(uOverrideHash);


    unsigned int uNumberOfItems = 0;
    xStream >> uNumberOfItems;
    xLoudout.SetNumberOfItems(uNumberOfItems);


    unsigned int uPlayerItemCount = 0;
    xStream >> uPlayerItemCount;

    unsigned int uItemCountOverride = 0;
    for (unsigned int u = 0; u < uNumberOfItems; u++) {


        xStream >> uOverrideHash;
        xLoudout.PushItemOverride(uOverrideHash);


        xStream >> uItemCountOverride;
        xLoudout.PushItemCountOverride(uItemCountOverride);
    }

    xLoudout.SetOverridesFlag(true);
    pxInfo->SetActorLoadout(xLoudout);

    return true;
}
// match: 0x01689950
bool Sniper2_Server::ProcessPlayerPausedMessage(const Asura_Message *pxMessage)
{
    if (!Asura_Network::IsServer()) {

        ASURA_ASSERT(false, "Should only be called on servers");
        return false;
    }

    bool bPaused = pxMessage->GetMsgID() == SNIPER2_MSGID_PAUSED;
    unsigned int uPlayerGuid = pxMessage->From;
    Sniper2_ServerEntity_PlayerInfo *pxRequesterPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(uPlayerGuid);
    Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xPlayerListConstIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);

    ASURA_ASSERT(pxRequesterPlayerInfo, "Can't find player info to process pause message");
    if (pxRequesterPlayerInfo != NULL) {

        if (bPaused) {

            bool bOtherPlayerHasPaused = false;
            while (!xPlayerListConstIt.Done()) {


                const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = xPlayerListConstIt.GetCurrent();
                if (pxPlayerInfo != NULL && pxPlayerInfo->GetGuid() != uPlayerGuid) {

                    bOtherPlayerHasPaused = bOtherPlayerHasPaused || pxPlayerInfo->IsPaused();
                }
                xPlayerListConstIt.Next();
            }


            pxRequesterPlayerInfo->SetPaused(!bOtherPlayerHasPaused);
            pxRequesterPlayerInfo->SetResumeRequest(false);
        }
        else {

            pxRequesterPlayerInfo->SetResumeRequest(true);


            unsigned short usResumeRequestCount = 0;
            while (!xPlayerListConstIt.Done()) {

                const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = xPlayerListConstIt.GetCurrent();
                usResumeRequestCount += (pxPlayerInfo != NULL && pxPlayerInfo->IsResumeRequested()) ? 1 : 0;
                xPlayerListConstIt.Next();
            }


            const Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo> *pxServerPlayerInfoList = Sniper2_ServerEntity_PlayerInfo::GetList();
            if (pxServerPlayerInfoList != NULL && usResumeRequestCount >= pxServerPlayerInfoList->GetNumEntries()) {

                Asura_Hashed_List_It<Sniper2_ServerEntity_PlayerInfo> xPlayerListIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);
                while (!xPlayerListIt.Done()) {

                    Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = xPlayerListIt.GetCurrent();
                    pxPlayerInfo->SetPaused(false);
                    pxPlayerInfo->SetResumeRequest(false);
                    xPlayerListIt.Next();
                }
            }
        }
    }


    unsigned int uPlayersPausedCounter = 0;
    xPlayerListConstIt.Restart();
    while (!xPlayerListConstIt.Done()) {

        const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = xPlayerListConstIt.GetCurrent();
        uPlayersPausedCounter += (pxPlayerInfo != NULL && pxPlayerInfo->IsPaused()) ? 1 : 0;
        xPlayerListConstIt.Next();
    }
    ASURA_ASSERT(uPlayersPausedCounter <= 1, "Only one player should be in control of the pause menu");

    return true;
}
// match: 0x01689F20
bool Sniper2_Server::ProcessPlayerActorCreateMessage(const Asura_Message *pxMessage)
{
    if (!Asura_Network::IsServer()) {

        ASURA_ASSERT(false, "Should only be called on servers.");
        return false;
    }

    const Sniper2_Message_CreatePlayerActor *pxData = static_cast<const Sniper2_Message_CreatePlayerActor *>(pxMessage->GetData());
    const unsigned int uPlayerGuid = pxMessage->GetFromGuid();

    Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(uPlayerGuid);

    if (pxData->m_bRespawn) {


        if (pxPlayerInfo == NULL) {

            return false;
        }


        Asura_Hashed_List_It<Sniper2_ServerEntity_Trap> xTrapList(Sniper2_ServerEntity_Trap::GetList(), true);
        while (!xTrapList.Done()) {

            Sniper2_ServerEntity_Trap *pxTrap = xTrapList.GetCurrent();
            if (pxTrap->GetOwnerGuid() == uPlayerGuid) {

                pxTrap->SetThisAndClientsAsDestroyed();
            }
            xTrapList.Next();
        }

        CreatePlayerActor(uPlayerGuid);
        return true;
    }

    if (pxPlayerInfo == NULL) {


        ASURA_ASSERTF(false, "Couldn't find player info %d. Perhaps they've already left.", uPlayerGuid);
        return false;
    }

    CreatePlayerActor(uPlayerGuid);
    return true;
}
// match: 0x0168A1A0
void Sniper2_Server::CreatePlayerInfo(unsigned int uGuid)
{
    if (!Asura_Network::IsServer()) {

        ASURA_ASSERT(false, "Should only be called on servers.");
        return;
    }


    Sniper2_ServerEntity_PlayerInfo *pxServerPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(uGuid);
    if (pxServerPlayerInfo != NULL) {

        return;
    }

    int iTeam = Sniper2_Settings::SNIPER2_NUM_TEAMS;
    int iPlayerSlot = SNIPER2_NUM_PLAYERSLOTS;


    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();
    const Asura_Lobby_Player *pxLobbyPlayer = pxLobby != NULL ? pxLobby->FindPlayer(uGuid) : NULL;
    if (pxLobbyPlayer != NULL) {

        if (Sniper2_Settings::IsTeamGameType(SNIPER2_NUM_GAMETYPES)) {

            iTeam = pxLobbyPlayer->GetTeamIndex();
        }

        const Sniper2_Lobby_Player_Data *pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(pxLobbyPlayer->GetProjectClientData()); // RULE-EXCEPTION: R4, GetProjectClientData returns const unsigned char *
        if (pxPlayerData != NULL) {

            iPlayerSlot = pxPlayerData->m_cReqPlayerSlot;
        }
    }


    if (iPlayerSlot == SNIPER2_NUM_PLAYERSLOTS) {


        iPlayerSlot = uGuid % SNIPER2_NUM_PLAYERSLOTS;
    }

    Sniper2_Game_Core::CreateServerPlayerInfo(uGuid, iPlayerSlot, iTeam, false);
}
// match: 0x0168A350
void Sniper2_Server::CreatePlayerActor(unsigned int uGuid)
{
    Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(uGuid);
    if (pxPlayerInfo == NULL) {


        ASURA_ASSERT(pxPlayerInfo, "Couldn't find player info in the server");
        return;
    }

    const Asura_Environment *pxEnv = Asura_Environment_System::GetEnvironment();
    if (pxEnv == NULL) {

        ASURA_ASSERT(false, "No environment! Can't spawn");
        return;
    }

    unsigned int uCurrentPuppet = pxPlayerInfo->GetPuppetGuid();
    if (uCurrentPuppet != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_Actor *pxServerEntity = Sniper2_ServerEntity_Actor::FindEntity(uCurrentPuppet);
        if (pxServerEntity != NULL && !pxServerEntity->IsRagdoll()) {



            return;
        }
    }

    const unsigned int uActorGuid = Asura_Entity_System::GetCreatedByGameGuid();
    Sniper2_ServerEntity_Actor::Create(uActorGuid);

    Sniper2_ServerEntity_Actor *const pxActor = Sniper2_ServerEntity_Actor::FindEntity(uActorGuid);
    if (pxActor == NULL) {

        ASURA_ASSERTF(false, "Failed to create player's actor with GUID %d.", uActorGuid);
        return;
    }

    const Asura_ServerEntity_StartPoint *pxStartPoint = NULL;
    Asura_Vector_3 xStartPos(Asura_Maths::ZeroVector3);
    Asura_Matrix_3x3 xStartOri(Asura_Maths::IdentityMatrix3x3);

    int iIndex = ChooseStartPointPlayerSlot(SNIPER2_PLAYER_SNIPER);











    if (Sniper2_Settings::IsMultiPlayer() && pxEnv->GetNumberOfStartPositions() > 1) {

        if (Sniper2_Settings::IsCoop()) {

            iIndex = ChooseStartPointCoop(pxPlayerInfo, pxEnv->GetNumberOfStartPositions());
        }
        else if (Sniper2_Settings::IsTeamGameType(SNIPER2_NUM_GAMETYPES)) {

            iIndex = ChooseStartPointTeamBased(pxPlayerInfo, pxEnv->GetNumberOfStartPositions());
        }
        else {

            iIndex = ChooseStartPointNoTeam(uActorGuid, pxEnv->GetNumberOfStartPositions());
        }
    }

    pxStartPoint = pxEnv->GetStartPointEntity<Asura_ServerEntity_StartPoint>(iIndex);
    xStartPos = pxEnv->GetStartPosition(iIndex);
    xStartOri = pxEnv->GetStartOrientation(iIndex);



    {
        const Asura_Blueprint *pxStartPointBP = NULL;

        if (pxStartPoint != NULL) {

            pxStartPointBP = Asura_Blueprint_System::GetBlueprintByHashID(pxStartPoint->GetBlueprintTypeHashID(), pxStartPoint->GetBlueprintHashID());
        }





        if (pxStartPointBP == NULL) {

            pxStartPointBP = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_STARTPOINT, uSNIPER2_BP_BASE);
        }

        if (pxStartPointBP != NULL) {

            pxActor->SetBlueprintHashID(pxStartPointBP->GetParameterAsHash(uSNIPER2_BP_TYPE_ACTOR_BLUEPRINT_HASH, 0));
            pxActor->SetStance(static_cast<Sniper2_ActorStance>(pxStartPointBP->GetParameterAsUInt(uSNIPER2_BLUEPRINT_PARAM_STARTPOINT_STANCE, SNIPER2_STAND)), NULL, false);
        }
    }

    pxActor->SetPosition(xStartPos);
    pxActor->SetOrientation(xStartOri);

    pxPlayerInfo->ChangePuppetGuid(uActorGuid);

    pxActor->InitFromBlueprint();

    if (pxPlayerInfo->GetActorLoadout().GetLoadoutBP()) {

        pxActor->SetActorLoadout(pxPlayerInfo->GetActorLoadout());
    }

    pxActor->PostLoadInitialise();



























}


// match: 0x0168AE60
void SortArray(float *afArray, int *afIndexArray, int iLength)
{
    int flag = 1;

    float temp;
    int tempIndex;
    for (int i = 1; i <= iLength && flag; i++) {

        flag = 0;
        for (int j = 0; j < iLength - 1; j++) {

            if (afArray[j + 1] > afArray[j]) {

                temp = afArray[j];
                afArray[j] = afArray[j + 1];
                afArray[j + 1] = temp;

                tempIndex = afIndexArray[j];
                afIndexArray[j] = afIndexArray[j + 1];
                afIndexArray[j + 1] = tempIndex;

                flag = 1;
            }
        }
    }
}
// match: 0x0168AFB0
int Sniper2_Server::ChooseStartPointCoop(Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo, int iNumSP)
{
    int iIndex = 0;
    unsigned int uActorGuid = pxPlayerInfo->GetPuppetGuid();

    Asura_Vector_3 *axStartPositionPos = new Asura_Vector_3[iNumSP];
    float *afScore = new float[iNumSP];
    int *aiIndexArray = new int[iNumSP];
    int *aiPlayer = new int[iNumSP];

    Asura_Hashed_List_ConstIt<Asura_ServerEntity_StartPoint> xIt(Asura_ServerEntity_StartPoint::GetList(), true);


    while (!xIt.Done()) {

        const Asura_ServerEntity_StartPoint *pxStartPoint = xIt.GetCurrent();
        axStartPositionPos[iIndex] = pxStartPoint->GetPosition();
        afScore[iIndex] = 999.0f;
        aiIndexArray[iIndex] = iIndex;
        Asura_Blueprint *pxBP = pxStartPoint->GetBlueprint();
        aiPlayer[iIndex] = 0;
        if (pxBP != NULL) {

            aiPlayer[iIndex] = pxBP->GetParameterAsInt(uSNIPER2_BLUEPRINT_PARAM_STARTPOINT_PLAYER, 0);
        }


        if (aiPlayer[iIndex] == pxPlayerInfo->GetPlayerSlot()) {


            afScore[iIndex] += 500.0f;
        }

        xIt.Next();
        iIndex++;
    }

    iIndex = 0;


    Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xPlayerIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);


    while (!xPlayerIt.Done()) {

        const Sniper2_ServerEntity_PlayerInfo *pxPlayer = xPlayerIt.GetCurrent();
        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxPlayer->GetPuppetGuid());


        if (pxActor != NULL && pxActor->GetGuid() != uActorGuid && !pxActor->IsDead()) {

            Asura_Vector_3 xPos(pxActor->GetPosition());
            Asura_Vector_3 xAim(pxActor->GetAimDirection());
            xAim.Normalise();
            for (int i = 0; i < iNumSP; i++) {

                Asura_Vector_3 xDiff = axStartPositionPos[i] - xPos;
                float fDist = xDiff.Normalise();


                if (fDist < 0.4f) {

                    afScore[i] = -999.0f;
                }
            }
        }

        xPlayerIt.Next();
    }


    SortArray(afScore, aiIndexArray, iNumSP);


    iIndex = aiIndexArray[0];
    delete[] axStartPositionPos;
    delete[] afScore;
    delete[] aiIndexArray;
    delete[] aiPlayer;

    return iIndex;
}
// match: 0x0168B710
int Sniper2_Server::ChooseStartPointNoTeam(unsigned int uActorGuid, int iNumSP)
{
    int iIndex = 0;
    Asura_Vector_3 *axStartPositionPos = new Asura_Vector_3[iNumSP];
    float *afMinDistance = new float[iNumSP];
    int *aiIndexArray = new int[iNumSP];

    Asura_Hashed_List_ConstIt<Asura_ServerEntity_StartPoint> xIt(Asura_ServerEntity_StartPoint::GetList(), true);


    while (!xIt.Done()) {

        const Asura_ServerEntity_StartPoint *pxStartPoint = xIt.GetCurrent();
        axStartPositionPos[iIndex] = pxStartPoint->GetPosition();
        afMinDistance[iIndex] = 999.0f;
        aiIndexArray[iIndex] = iIndex;
        xIt.Next();
        iIndex++;
    }

    iIndex = 0;


    Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xPlayerIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);

    while (!xPlayerIt.Done()) {

        const Sniper2_ServerEntity_PlayerInfo *pxPlayer = xPlayerIt.GetCurrent();
        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxPlayer->GetPuppetGuid());


        if (pxActor != NULL && pxActor->GetGuid() != uActorGuid && !pxActor->IsDead()) {

            Asura_Vector_3 xPos(pxActor->GetPosition());
            Asura_Vector_3 xAim(pxActor->GetAimDirection());
            xAim.Normalise();
            xPos.y -= 1.5f;
            Asura_Vector_3 xDiff;
            float fDist;
            float fPenalty;
            for (int i = 0; i < iNumSP; i++) {

                xDiff = axStartPositionPos[i] - xPos;
                fDist = xDiff.Magnitude();
                xDiff.Normalise();
                if (xAim * xDiff > 0.8f) {



                    fPenalty = 37.5f - Asura_Maths::ArcCosine(xAim * xDiff);
                }
                else {

                    fPenalty = 0.0f;
                }


                if (fDist < afMinDistance[i]) {

                    afMinDistance[i] = fDist;
                }
            }
        }
        xPlayerIt.Next();
    }












    SortArray(afMinDistance, aiIndexArray, iNumSP);



    iIndex = aiIndexArray[0];

    delete[] axStartPositionPos;
    delete[] afMinDistance;
    delete[] aiIndexArray;

    return iIndex;
}

// match: 0x0168BD70
int Sniper2_Server::ChooseStartPointTeamBased(Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo, int iNumSP)
{
    int iIndex = 0;
    unsigned int uActorGuid = pxPlayerInfo->GetPuppetGuid();

    Asura_Vector_3 *axStartPositionPos = new Asura_Vector_3[iNumSP];
    float *afScore = new float[iNumSP];
    int *aiIndexArray = new int[iNumSP];

    Asura_Hashed_List_ConstIt<Asura_ServerEntity_StartPoint> xIt(Asura_ServerEntity_StartPoint::GetList(), true);


    while (!xIt.Done()) {

        const Asura_ServerEntity_StartPoint *pxStartPoint = xIt.GetCurrent();
        axStartPositionPos[iIndex] = pxStartPoint->GetPosition();
        afScore[iIndex] = 999.0f;
        aiIndexArray[iIndex] = iIndex;
        xIt.Next();
        iIndex++;
    }

    iIndex = 0;


    Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xPlayerIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);

    Sniper2_Settings::Team eMyTeam = pxPlayerInfo->GetMultiplayerTeam();
    Asura_Vector_3 xMyTeamCenter(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xEnnemyPlayersCenter(0.0f, 0.0f, 0.0f);
    unsigned int uMyTeamNumPlayers = 0;
    unsigned int uEnnemyPlayers = 0;


    while (!xPlayerIt.Done()) {

        const Sniper2_ServerEntity_PlayerInfo *pxPlayer = xPlayerIt.GetCurrent();
        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxPlayer->GetPuppetGuid());


        if (pxActor != NULL && pxActor->GetGuid() != uActorGuid && !pxActor->IsDead()) {

            if (pxPlayer->GetMultiplayerTeam() == eMyTeam) {

                uMyTeamNumPlayers++;
                xMyTeamCenter += pxActor->GetPosition();
            }
            else {

                uEnnemyPlayers++;
                xEnnemyPlayersCenter += pxActor->GetPosition();
            }
        }
        xPlayerIt.Next();
    }

    xEnnemyPlayersCenter /= uEnnemyPlayers * 1.0f;
    xMyTeamCenter /= uMyTeamNumPlayers * 1.0f;


    xPlayerIt.Restart();
    while (!xPlayerIt.Done()) {

        const Sniper2_ServerEntity_PlayerInfo *pxPlayer = xPlayerIt.GetCurrent();
        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxPlayer->GetPuppetGuid());


        if (pxActor != NULL && pxActor->GetGuid() != uActorGuid && !pxActor->IsDead()) {

            Asura_Vector_3 xPos(pxActor->GetPosition());
            Asura_Vector_3 xAim(pxActor->GetAimDirection());
            xAim.Normalise();
            bool bSameTeam = pxPlayer->GetMultiplayerTeam() == eMyTeam;
            for (int i = 0; i < iNumSP; i++) {

                Asura_Vector_3 xDiff = axStartPositionPos[i] - xPos;
                float fDist = xDiff.Normalise();


                if (fDist < 0.4f) {

                    afScore[i] = -999.0f;
                }
                else if (!bSameTeam) {

                    float fPenalty = 0.0f;
                    if (xAim * xDiff > 0.8f) {



                        fPenalty = 37.5f - Asura_Maths::ArcCosine(xAim * xDiff);
                    }

                    Asura_Vector_3 xToOtherTeam = axStartPositionPos[i] - xEnnemyPlayersCenter;
                    Asura_Vector_3 xToMyTeam = axStartPositionPos[i] - xMyTeamCenter;
                    float fDistToMyTeam = xToMyTeam.Magnitude();
                    float fDistToOtherTeam = xToOtherTeam.Magnitude();



                    float fScore = fDist + fDistToOtherTeam - fDistToMyTeam - fPenalty;

                    if (fScore < afScore[i]) {

                        afScore[i] = fScore;
                    }
                }
            }
        }
        xPlayerIt.Next();
    }












    SortArray(afScore, aiIndexArray, iNumSP);


    iIndex = aiIndexArray[Asura_Random::GetInt(0, Asura_Maths::ClampToRange<int>(5, 0, iNumSP - 1))];
    delete[] axStartPositionPos;
    delete[] afScore;
    delete[] aiIndexArray;

    return iIndex;
}
// match: 0x0168C800
int Sniper2_Server::ChooseStartPointPlayerSlot(PlayerSlot ePlayerSlot)
{
    int iIndex = -1;

    const Asura_Hashed_List<Asura_ServerEntity_StartPoint> *pxStartPointList = Asura_ServerEntity_StartPoint::GetList();
    if (pxStartPointList != NULL && pxStartPointList->GetNumEntries() > 0) {

        iIndex = 0;
        Asura_Hashed_List_ConstIt<Asura_ServerEntity_StartPoint> xIt(pxStartPointList, true);


        while (!xIt.Done()) {

            int iCurrentPlayerSlot = 0;
            const Asura_ServerEntity_StartPoint *pxStartPoint = xIt.GetCurrent();
            Asura_Blueprint *pxBP = pxStartPoint->GetBlueprint();
            if (pxBP != NULL) {

                iCurrentPlayerSlot = pxBP->GetParameterAsInt(uSNIPER2_BLUEPRINT_PARAM_STARTPOINT_PLAYER, 0);
            }


            if (iCurrentPlayerSlot == ePlayerSlot) {


                break;
            }

            iIndex++;
            xIt.Next();
        }

        if (iIndex < 0 || iIndex >= pxStartPointList->GetNumEntries()) {

            ASURA_ASSERT(false, "Invalid start point selected, using the first available instead");
            iIndex = 0;
        }
    }

    return iIndex;
}
// match: 0x0168C9D0
void Sniper2_Server::PlayerConnected(const unsigned int uGuid)
{

}
// match: 0x0168CA00
void Sniper2_Server::AddClientForInitialisation(const unsigned int uGuid)
{
    AwaitingInitialisationData *pxInitialisationData = new AwaitingInitialisationData;
    if (pxInitialisationData == NULL) {


        ASURA_ASSERTF(false, "Failed to create player with GUID %d.", uGuid);

        Asura_Network::RemovePlayer(uGuid, ASURA_NDR_SERVERFULL);
        return;
    }

    pxInitialisationData->m_uClientGuid = uGuid;
    pxInitialisationData->m_eState = AwaitingInitialisationData::WAITING;

    s_xClientsInitialising.Push_Front(pxInitialisationData);
}
// match: 0x0168CB80
void Sniper2_Server::SetupClientForInitialisation(const unsigned int uGuid)
{
    Asura_ListElt<AwaitingInitialisationData *> *pxELT = s_xClientsInitialising.FindByGuidPtrT(uGuid);
    ASURA_ASSERT(pxELT && pxELT->Data(), "Can't find client in initialisation list. Should be WAITING.");
    if (pxELT != NULL && pxELT->Data() != NULL) {

        pxELT->Data()->m_eState = AwaitingInitialisationData::STARTED;
    }

    Asura_Network::RegisterClientForCreateMessages(uGuid);


    Asura_Network::AddClientToIgnoreNetMsgUpdatesList(uGuid);

}
