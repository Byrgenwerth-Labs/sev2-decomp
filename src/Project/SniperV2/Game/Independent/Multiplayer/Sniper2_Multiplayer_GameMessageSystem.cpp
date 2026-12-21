#include "Multiplayer/Sniper2_Multiplayer_GameMessageSystem.h"
#include "Core/Sniper2_Core.h"
#include "Network/Online/Asura_Chat.h"
#include "FrontEnd/Sniper2_Frontend_Multiplayer.h"
#include "Core/Asura_Timers.h"
#include "Interface/Asura_CommandConsole.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_ClientProjectile_GenericProjectile.h"
#include "Entity/PhysicalObject/Trap/Sniper2_ClientEntity_Trap.h"

// data: 0x01A3A6F4
static float s_fSPAMBOX_MSG_TIME_INGAME = 5.0f;

// data: 0x01E6A7C8
Sniper2_Multiplayer_GameMessageSystem::Sniper2_SpamMsg_Lobby_Queue *Sniper2_Multiplayer_GameMessageSystem::s_pxSpamMessagesLobby = NULL;
// data: 0x01E6A7CC
Sniper2_Multiplayer_GameMessageSystem::Sniper2_SpamMsg_InGame_Queue *Sniper2_Multiplayer_GameMessageSystem::s_pxSpamMessagesInGame = NULL;
// data: 0x01E6A7D0
Sniper2_Multiplayer_GameMessageSystem::Sniper2_KilledMsg_Queue *Sniper2_Multiplayer_GameMessageSystem::s_pxKilledMessages = NULL;
// data: 0x01E6A7D4
bool Sniper2_Multiplayer_GameMessageSystem::s_bInitialised = false;































// match: 0x017B0010
// Sniper2_Multiplayer_GameMessageSystem::Initialise
void Sniper2_Multiplayer_GameMessageSystem::Initialise()
{

    Sniper2_Multiplayer_GameMessageSystem::AddConsoleCmdsAndVars();

    Asura_Chat_System::ClearHistory();
    Asura_Chat_System::SetProjectTextMessageCallback(Sniper2_Multiplayer_GameMessageSystem::AddSpamMessage_PlayerTextMessage);


    Sniper2_Multiplayer_GameMessageSystem::CleanupMessageQueues();


    if (Sniper2_Core::GetPendingGamestate() == SNIPER2_GAMESTATE_FRONT_END) {

        Sniper2_Multiplayer_GameMessageSystem::s_pxSpamMessagesLobby = new Sniper2_Message_Queue<Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry,50>,Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry>;

    } else {

        Sniper2_Multiplayer_GameMessageSystem::s_pxSpamMessagesInGame = new Sniper2_Message_Queue<Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry,6>,Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry>;
        Sniper2_Multiplayer_GameMessageSystem::s_pxKilledMessages = new Sniper2_Message_Queue<Asura_Collection_ArrayWrapper<Sniper2_Multiplayer_GameMessageSystem::KilledMessageEntry,8>,Sniper2_Multiplayer_GameMessageSystem::KilledMessageEntry>;

        Sniper2_FrontEnd_Multiplayer::RequestSpamBox();
    }

    Sniper2_Multiplayer_GameMessageSystem::s_bInitialised = true;
}










// match: 0x017B0220
// Sniper2_Multiplayer_GameMessageSystem::Update
void Sniper2_Multiplayer_GameMessageSystem::Update()
{
    if (!Sniper2_Multiplayer_GameMessageSystem::s_bInitialised) {
        return;
    }
    if (Sniper2_Core::GetGamestate() != SNIPER2_GAMESTATE_FRONT_END) {
        bool bRemainingQueueValid;
        Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry *pxSpamMessage;
        Sniper2_Multiplayer_GameMessageSystem::KilledMessageEntry *pxKilledMessage;
        float fServerAbsoluteTime;
        bRemainingQueueValid = false;
        pxSpamMessage = NULL;
        pxKilledMessage = NULL;
        fServerAbsoluteTime = Asura_Timers::GetServerAbsoluteTime();
        while (!bRemainingQueueValid) {
            pxSpamMessage = Sniper2_Multiplayer_GameMessageSystem::s_pxSpamMessagesInGame->GetBack();
            if (pxSpamMessage != NULL && fServerAbsoluteTime - pxSpamMessage->m_fEntryTime > s_fSPAMBOX_MSG_TIME_INGAME) {
                Sniper2_Multiplayer_GameMessageSystem::s_pxSpamMessagesInGame->PopBack();
            } else {
                bRemainingQueueValid = true;
            }
        }
        bRemainingQueueValid = false;
        while (!bRemainingQueueValid) {
            pxKilledMessage = Sniper2_Multiplayer_GameMessageSystem::s_pxKilledMessages->GetBack();
            if (pxKilledMessage != NULL && fServerAbsoluteTime - pxKilledMessage->m_fEntryTime > s_fSPAMBOX_MSG_TIME_INGAME) {
                Sniper2_Multiplayer_GameMessageSystem::s_pxKilledMessages->PopBack();
            } else {
                bRemainingQueueValid = true;
            }
        }
    }
}










// match: 0x017B0360
// Sniper2_Multiplayer_GameMessageSystem::Render
void Sniper2_Multiplayer_GameMessageSystem::Render()
{
}
// match: 0x017B0390
// Sniper2_Multiplayer_GameMessageSystem::Shutdown
void Sniper2_Multiplayer_GameMessageSystem::Shutdown()
{
    Sniper2_FrontEnd_Multiplayer::ReleaseSpamBox(false);
    Sniper2_FrontEnd_Multiplayer::ReleaseChatEntry();
    Sniper2_Multiplayer_GameMessageSystem::CleanupMessageQueues();
    Asura_Chat_System::ClearHistory();
    Asura_Chat_System::SetProjectTextMessageCallback(NULL);
    Sniper2_Multiplayer_GameMessageSystem::s_bInitialised = false;
}



// match: 0x017B0410
// Sniper2_Multiplayer_GameMessageSystem::OnActorGetsKilled
void Sniper2_Multiplayer_GameMessageSystem::OnActorGetsKilled(unsigned int uExecutorGuid, unsigned int uVictimGuid, unsigned int uDamageType, bool bStealth)
{
    Sniper2_ClientEntity_Actor *pxVictimActor;
    Sniper2_ClientEntity_PlayerInfo *pxVictimPlayerInfo;
    SNIPER2_DEATH_TYPE eDeathType;
    Sniper2_ClientEntity_Actor *pxExecutorActor;
    Sniper2_ClientProjectile_GenericProjectile *pxProjSource;
    Sniper2_ClientEntity_Trap *pxTrap;
    Sniper2_ClientEntity_PlayerInfo *pxAttackerPlayerInfo;
    Sniper2_ClientEntity_PlayerInfo *pxExecutorPlayerInfo;
    pxVictimActor = Sniper2_ClientEntity_Actor::FindEntity(uVictimGuid);
    if (pxVictimActor != NULL) {
        pxVictimPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(pxVictimActor->GetPlayerInfoGuid());
        if (pxVictimPlayerInfo != NULL) {
            eDeathType = SNIPER2_DT_SUICIDE;
            pxExecutorActor = Sniper2_ClientEntity_Actor::FindEntity(uExecutorGuid);
            if (pxExecutorActor == NULL) {
                pxProjSource = Sniper2_ClientProjectile_GenericProjectile::FindEntity(uExecutorGuid);
                if (pxProjSource != NULL) {
                    pxExecutorActor = Sniper2_ClientEntity_Actor::FindEntity(pxProjSource->GetOwnerGuid());
                    if (pxProjSource->GetTargetGuid() != uVictimGuid) {
                        eDeathType = SNIPER2_DT_GRENADE;
                    } else {
                        eDeathType = SNIPER2_DT_RIFLE;
                    }
                } else {
                    pxTrap = Sniper2_ClientEntity_Trap::FindEntity(uExecutorGuid);
                    if (pxTrap != NULL) {
                        eDeathType = SNIPER2_DT_TRAP;
                        pxAttackerPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(pxTrap->GetOwnerGuid());
                        if (pxAttackerPlayerInfo != NULL) {
                            pxExecutorActor = Sniper2_ClientEntity_Actor::FindEntity(pxAttackerPlayerInfo->GetPuppetGuid());
                        }
                    }
                }
            } else {
                if (pxExecutorActor->GetPlayerInfoGuid() != pxVictimActor->GetPlayerInfoGuid()) {
                    eDeathType = SNIPER2_DT_OTHER;
                }
            }
            if (pxExecutorActor != NULL && eDeathType != SNIPER2_DT_SUICIDE) {
                pxExecutorPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(pxExecutorActor->GetPlayerInfoGuid());
                Sniper2_Multiplayer_GameMessageSystem::AddKilledMessage_PlayerKilledPlayer(pxExecutorPlayerInfo, pxVictimPlayerInfo, eDeathType);
                return;
            }
            Sniper2_Multiplayer_GameMessageSystem::AddKilledMessage_PlayerKilledPlayer(NULL, pxVictimPlayerInfo, eDeathType);
        }
    }
}





















// match: 0x017B0680
// Sniper2_Multiplayer_GameMessageSystem::AddConsoleCmdsAndVars
void Sniper2_Multiplayer_GameMessageSystem::AddConsoleCmdsAndVars()
{
    if (!Asura_CommandConsole::CmdExists(L"Multiplayer.GetSpamMessageByIndex")) {
        Asura_CommandConsole::AddCmd(L"Multiplayer.GetSpamMessageByIndex", Sniper2_Multiplayer_GameMessageSystem::GetSpamMessageByIndex);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageKillerIcon", Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageKillerIcon);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageKillerName", Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageKillerName);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageWeaponName", Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageWeaponName);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageDeathIcon", Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageDeathIcon);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageVictimIcon", Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageVictimIcon);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageVictimName", Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageVictimName);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageExtraInfo", Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageExtraInfo);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageHasExtraInfo", Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageHasExtraInfo);
    }
}
