#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Messages.h"
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Stats.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Confirm.h"
#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Restart.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Network/Sniper2_Message_Data.h"
#include "Entity/Sniper2_Messages.h"
#include "Network/Sniper2_Player.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_String.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Ragdoll/Asura_Ragdoll_Wrapper.h"
#include "GUIMenu/Asura_GUIMenu_MessageBoxes.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"














// data: 0x01A36510
static unsigned int uSNIPER2_GUIMENU_TEXT_REQUEST_DENIED = 0xF8A9C180u;
// data: 0x01A36514
static unsigned int uSNIPER2_GUIMENU_TEXT_REQUEST_CANCELED = 0x3970E53Eu;
// data: 0x01E65F38
Asura_Hashed_List<Sniper2_ClientEntity_PlayerInfo> Sniper2_ClientEntity_PlayerInfo::s_xList(4);




















// match: 0x01625770
Sniper2_ClientEntity_PlayerInfo::Sniper2_ClientEntity_PlayerInfo(unsigned short usClassification, unsigned int uGuid, Sniper2_PlayerInfo_Stats &xStats) : Asura_Entity(usClassification, uGuid), Asura_ClientEntity_ActorController(usClassification, uGuid), m_xStats(xStats), m_ePlayerSlot(SNIPER2_PLAYER_SNIPER), m_uPatchHash(0), m_xPatchIcon(Sniper2_Multiplayer_GameMessageSystem::BlankMessageEntryIcon), m_uAccoladeHash(0), m_xAccoladeIcon(Sniper2_Multiplayer_GameMessageSystem::BlankMessageEntryIcon), m_uAccoladeTextHash(0), m_bAllowToRespawn(true), m_bIsPaused(false), m_bHasCheckpoint(false)
{

    Asura_PrintfToBfr(m_awcPlayerName, L"Player%d", 32u, true, GetGuid());

    Asura_Entity_Client::AddToUpdateableClientList(this);


    if (!Sniper2_Settings::IsTeamGameType(4))
    {
        Sniper2_Multiplayer_Game::AddPlayerToTeam(Sniper2_Settings::SNIPER2_TEAM_ONE, GetGuid());
    }

    SetCanBeFrozen(false);
    s_xList.AddToList(this, true);
}
// match: 0x01625A60
Sniper2_ClientEntity_PlayerInfo::~Sniper2_ClientEntity_PlayerInfo()
{
    if (GetMultiplayerTeam() < Sniper2_Settings::SNIPER2_NUM_TEAMS)
    {
        Sniper2_Multiplayer_Game::RemovePlayerFromTeam(GetMultiplayerTeam(), GetGuid());
    }
    else if (!Sniper2_Settings::IsTeamGameType(4))
    {
        Sniper2_Multiplayer_Game::RemovePlayerFromTeam(Sniper2_Settings::SNIPER2_TEAM_ONE, GetGuid());
    }

    Asura_Entity_Client::RemoveFromUpdateableClientList(this);
    s_xList.RemoveFromList(this);
}
// match: 0x01625BF0
bool Sniper2_ClientEntity_PlayerInfo::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL)
    {
        return false;
    }


    switch (pxMessage->GetMsgID())
    {
    case ASURA_MSG_CLIENTCREATE:
    {
        const Sniper2_Message_PlayerInfo_ClientCreate *pxData = static_cast<const Sniper2_Message_PlayerInfo_ClientCreate *>(pxMessage->GetData());
        if (pxData != NULL)
        {
            ProcessClientCreate(pxData, pxMessage->GetSentTime());
        }
    }
        return true;

    case ASURA_MSG_CLIENTUPDATE:
    {
        const Sniper2_Message_PlayerInfo_ClientUpdate *pxData = static_cast<const Sniper2_Message_PlayerInfo_ClientUpdate *>(pxMessage->GetData());
        if (pxData != NULL)
        {
            ProcessClientUpdate(pxData, pxMessage->GetSentTime());
        }
    }
        return true;

    case ASURA_MSG_DESTRUCT:
    {





        PARENT::HandleMessage(pxMessage);

        return true;
    }
    case ASURA_MSG_TRIGGER_REWARD_EVENT:
    {
        if (Sniper2_Game_Core::IsLocalPlayer(GetGuid()))
        {
            Asura_Network::Forward(pxMessage, 1u, 999u, false, true);
        }
        return true;
    }
    case SNIPER2_MSGID_ACTION_QUERY:
    {

        if (!Sniper2_Game_Core::IsLocalPlayer(pxMessage->GetFromGuid()))
        {

            return true;
        }
        const Sniper2_Message_ActionQuery *pxData = static_cast<const Sniper2_Message_ActionQuery *>(pxMessage->GetData());
        if (pxData != NULL)
        {
            Sniper2_GameState_Action eAction = static_cast<Sniper2_GameState_Action>(pxData->m_ucAction);
            Asura_GUIMenu_MessageBox_System::CloseAllMessageBoxes();
            Sniper2_GUIMenu_MessageBox_Restart::GetInstance().Open(SNIPER2_RESTART_STATUS_RESPONSE, eAction);
        }
        return true;
    }


    case SNIPER2_MSGID_ACTION_RESPONSE:
        if (Sniper2_Game_Core::IsLocalPlayer(pxMessage->GetFromGuid()))
        {

            const Sniper2_Message_ActionResponse *pxActionResponseData = static_cast<const Sniper2_Message_ActionResponse *>(pxMessage->GetData());
            if (pxActionResponseData != NULL)
            {
                if (!pxActionResponseData->m_bOK)
                {
                    if (pxActionResponseData->m_ucAction == 3)
                    {
                        Asura_GUIMenu_MessageBox_System::CloseAllMessageBoxes();
                        Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().OpenConfirmExecute(NULL, NULL, Asura_GUIMenu_MessageBox::BUTTON_OK, false);
                        Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().SetConfirmationText(uSNIPER2_GUIMENU_TEXT_REQUEST_CANCELED);
                    }
                    else
                    {
                        Asura_GUIMenu_MessageBox_System::CloseAllMessageBoxes();
                        Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().OpenConfirmExecute(NULL, NULL, Asura_GUIMenu_MessageBox::BUTTON_OK, false);
                        Sniper2_GUIMenu_MessageBox_Confirm::GetInstance().SetConfirmationText(uSNIPER2_GUIMENU_TEXT_REQUEST_DENIED);
                    }
                }
            }
        }
        return true;



    case SNIPER2_MSGID_KILLSCORE:
        if (Sniper2_Game_Core::IsLocalPlayer(GetGuid()))
        {
            const Sniper2_Message_KillScore *pxData = static_cast<const Sniper2_Message_KillScore *>(pxMessage->GetData());
            if (pxData != NULL)
            {
                m_xStats.RecordScore(pxData->m_uShotTicket, pxData->m_fScore, pxData->m_uKills, pxData->m_bIsScoped);
            }
        }
        return true;
    }







    Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(GetPuppetGuid());
    if (pxActor != NULL && pxActor->HandleMessage(pxMessage))
    {
        return true;
    }


    return PARENT::HandleMessage(pxMessage);
}
// match: 0x01626040
void Sniper2_ClientEntity_PlayerInfo::Update()
{
    PARENT::Update();

    m_xStats.Update();
}
// match: 0x016260C0
void Sniper2_ClientEntity_PlayerInfo::PostCreateInitialise()
{
    PARENT::PostCreateInitialise();
}
// match: 0x01626120
void Sniper2_ClientEntity_PlayerInfo::ProcessClientUpdate(const Sniper2_Message_PlayerInfo_ClientUpdate *pxData, const float fServerTime)
{

    pxData->AsuraActorController_ReadFromMessage(this, fServerTime);

    SetAllowToRespawn(pxData->GetAllowToRespawn());
    SetPaused(pxData->GetPlayerPaused());
    SetHasCheckpoint(pxData->GetHasCheckpoint());
}
// match: 0x016263A0
void Sniper2_ClientEntity_PlayerInfo::ProcessClientCreate(const Sniper2_Message_PlayerInfo_ClientCreate *pxData, const float fServerTime)
{
    ProcessClientUpdate(pxData, fServerTime);

    pxData->Extract(this);

    InitFromBlueprint();
}
// match: 0x01626420
void Sniper2_ClientEntity_PlayerInfo::ChangePuppetGuid(const unsigned int uNewGuid)
{
    if (GetPuppetGuid() == uNewGuid)
    {
        return;
    }


    if (Sniper2_Game_Core::IsLocalPlayer(GetGuid()))
    {
        Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
        if (pxPlayer != NULL)
        {
            pxPlayer->SetPuppetGuid(uNewGuid);
        }
    }

    unsigned int uPreviousPuppetGuid = GetPuppetGuid();
    if (GetPuppetGuid() != 999u)
    {

        Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(GetPuppetGuid());
        if (pxActor != NULL)
        {
            ASURA_ASSERT(pxActor->GetPlayerInfoGuid() == GetGuid(), "Attached actor mismatch. Message ordering problem?");
            pxActor->DisconnectPlayer();



            pxActor->m_bIsLocalPlayerFromCreateMessage = false;
        }







        PARENT::ChangePuppetGuid(999u);
    }

    if (uNewGuid != 999u)
    {

        Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(uNewGuid);
        if (pxActor != NULL && !pxActor->IsRagdoll())
        {
            pxActor->MakePlayer(GetGuid());






            PARENT::ChangePuppetGuid(uNewGuid);
        }
    }

    if (uPreviousPuppetGuid != 999u)
    {

        Sniper2_ClientEntity_Actor *pxPreviousPuppet = Sniper2_ClientEntity_Actor::FindEntity(uPreviousPuppetGuid);
        if (pxPreviousPuppet != NULL && pxPreviousPuppet->GetAnimationHandler())
        {

            Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = pxPreviousPuppet->GetAnimationHandler();
            if (pxAnimHandler != NULL)
            {
                Asura_Ragdoll_Wrapper *pxRagdollWrapper = Asura_Ragdoll_Wrapper::GetRagdollWrapper(pxAnimHandler->GetRagdollHandle());
                if (pxRagdollWrapper != NULL)
                {
                    pxRagdollWrapper->SetShouldFadeOut(true);
                    pxRagdollWrapper->SetAsFadingOut();
                }
            }
        }
    }

}
// match: 0x01626790
void Sniper2_ClientEntity_PlayerInfo::SetMultiplayerTeam(Sniper2_Settings::Team eMultiplayerTeam)
{
    m_xStats.SetMultiplayerTeam(eMultiplayerTeam);
}
// match: 0x016267F0
Sniper2_Settings::Team Sniper2_ClientEntity_PlayerInfo::GetMultiplayerTeam() const
{
    return m_xStats.GetMultiplayerTeam();
}
// match: 0x01626890
void Sniper2_ClientEntity_PlayerInfo::SetPlayerSlot(PlayerSlot ePlayerSlot)
{
    m_ePlayerSlot = ePlayerSlot;
}
// match: 0x016268E0
PlayerSlot Sniper2_ClientEntity_PlayerInfo::GetPlayerSlot() const
{
    return m_ePlayerSlot;
}

// match: 0x01626920
void Sniper2_ClientEntity_PlayerInfo::SetPatch(unsigned int uPatchHash)
{
    m_uPatchHash = uPatchHash;
    m_xPatchIcon = Sniper2_Multiplayer_GameMessageSystem::BlankMessageEntryIcon;
}
// match: 0x016269A0
void Sniper2_ClientEntity_PlayerInfo::SetAccolade(unsigned int uAccoladeHash)
{
    m_uAccoladeHash = uAccoladeHash;
    m_xAccoladeIcon = Sniper2_Multiplayer_GameMessageSystem::BlankMessageEntryIcon;
}

// match: 0x01626A20
Sniper2_ClientEntity_PlayerInfo *Sniper2_ClientEntity_PlayerInfo::Create(const Asura_Message *pxCreateMessage, Sniper2_PlayerInfo_Stats &xStats)
{
    if (pxCreateMessage != NULL)
    {
        ASURA_ASSERT(pxCreateMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "Should only create a client player info from an create message.");
        Sniper2_ClientEntity_PlayerInfo *pxEntity = new Sniper2_ClientEntity_PlayerInfo(SNIPER2_ENTITYCLASS_PLAYERINFO, pxCreateMessage->From, xStats);
        if (pxEntity != NULL)
        {
            pxEntity->HandleMessage(pxCreateMessage);
        }

        return pxEntity;
    }

    return NULL;
}
// match: 0x01626BB0
Asura_Entity *Sniper2_ClientEntity_PlayerInfo::Create(const Asura_Message *pxCreateMessage)
{
    if (pxCreateMessage != NULL)
    {
        ASURA_ASSERT(pxCreateMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "Should only create a client player info from an create message.");

        if (!Sniper2_Game_Core::GetPlayerInfoStatsList())
        {
            ASURA_ASSERT(false, "The Sniper2_PlayerInfo_Stats list has not been created in Sniper2_Game_Core");
            return NULL;
        }


        if (!Sniper2_Game_Core::GetPlayerInfoStatsList()->FindObject(pxCreateMessage->From, true))
        {
            Sniper2_PlayerInfo_Stats *pxStats = new Sniper2_PlayerInfo_Stats(pxCreateMessage->From);
            Sniper2_Game_Core::GetPlayerInfoStatsList()->AddToList(pxStats, true);
        }

        Sniper2_PlayerInfo_Stats *pxStats = Sniper2_Game_Core::GetPlayerInfoStatsList()->FindObject(pxCreateMessage->From, true);
        if (pxStats != NULL)
        {
            Sniper2_ClientEntity_PlayerInfo *pxClient = Create(pxCreateMessage, *pxStats);
            if (pxClient != NULL)
            {
                pxStats->SetPlayerName(pxClient->GetPlayerName());
                return pxClient;
            }

            ASURA_ASSERTF(pxClient, "Failed to create client PlayerInfo with GUID %d.", pxCreateMessage->From);
        }

        ASURA_ASSERT(pxStats, "Sniper2_ClientEntity_PlayerInfo::Create(...) can't find stat for client player info!");
    }

    return NULL;
}
// match: 0x01626F80
void Sniper2_ClientEntity_PlayerInfo::InitialisePlayerData(const wchar_t *pwcCurrentPlayerName)
{
    Asura_StringUtil::Copy(m_awcPlayerName, pwcCurrentPlayerName, 32u);
}
// match: 0x01626FF0
void Sniper2_ClientEntity_PlayerInfo::InitFromBlueprint()
{
    const Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(GetPuppetGuid());
    (void)pxActor; // RULE-EXCEPTION: R17, PDB local pxActor is unused and triggers C4189 under -W4 -WX













}
