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
void Sniper2_Multiplayer_GameMessageSystem::Initialise()
{

    AddConsoleCmdsAndVars();

    Asura_Chat_System::ClearHistory();
    Asura_Chat_System::SetProjectTextMessageCallback(AddSpamMessage_PlayerTextMessage);


    CleanupMessageQueues();


    if (Sniper2_Core::GetPendingGamestate() == SNIPER2_GAMESTATE_FRONT_END) {

        s_pxSpamMessagesLobby = new Sniper2_SpamMsg_Lobby_Queue;

    } else {

        s_pxSpamMessagesInGame = new Sniper2_SpamMsg_InGame_Queue;
        s_pxKilledMessages = new Sniper2_KilledMsg_Queue;

        Sniper2_FrontEnd_Multiplayer::RequestSpamBox();
    }

    s_bInitialised = true;
}
// match: 0x017B0220
void Sniper2_Multiplayer_GameMessageSystem::Update()
{
    if (!s_bInitialised) {

        return;
    }


    if (Sniper2_Core::GetGamestate() != SNIPER2_GAMESTATE_FRONT_END) {

        bool bRemainingQueueValid = false;
        SpamMessageEntry *pxSpamMessage = NULL;
        KilledMessageEntry *pxKilledMessage = NULL;
        float fServerAbsoluteTime = Asura_Timers::GetServerAbsoluteTime();


        while (!bRemainingQueueValid) {

            pxSpamMessage = s_pxSpamMessagesInGame->GetBack();
            if (pxSpamMessage != NULL && fServerAbsoluteTime - pxSpamMessage->m_fEntryTime > s_fSPAMBOX_MSG_TIME_INGAME) {

                s_pxSpamMessagesInGame->PopBack();

            } else {

                bRemainingQueueValid = true;
            }
        }

        bRemainingQueueValid = false;
        while (!bRemainingQueueValid) {

            pxKilledMessage = s_pxKilledMessages->GetBack();
            if (pxKilledMessage != NULL && fServerAbsoluteTime - pxKilledMessage->m_fEntryTime > s_fSPAMBOX_MSG_TIME_INGAME) {

                s_pxKilledMessages->PopBack();

            } else {

                bRemainingQueueValid = true;
            }
        }
    }
}
// match: 0x017B0360
void Sniper2_Multiplayer_GameMessageSystem::Render()
{
}
// match: 0x017B0390
void Sniper2_Multiplayer_GameMessageSystem::Shutdown()
{

    Sniper2_FrontEnd_Multiplayer::ReleaseSpamBox(false);
    Sniper2_FrontEnd_Multiplayer::ReleaseChatEntry();


    CleanupMessageQueues();

    Asura_Chat_System::ClearHistory();
    Asura_Chat_System::SetProjectTextMessageCallback(NULL);

    s_bInitialised = false;
}
// match: 0x017B0410
void Sniper2_Multiplayer_GameMessageSystem::OnActorGetsKilled(unsigned int uExecutorGuid, unsigned int uVictimGuid, unsigned int uDamageType, bool bStealth)
{

    Sniper2_ClientEntity_Actor *pxVictimActor = Sniper2_ClientEntity_Actor::FindEntity(uVictimGuid);
    if (pxVictimActor != NULL) {


        Sniper2_ClientEntity_PlayerInfo *pxVictimPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(pxVictimActor->GetPlayerInfoGuid());
        if (pxVictimPlayerInfo != NULL) {

            SNIPER2_DEATH_TYPE eDeathType = SNIPER2_DT_SUICIDE;


            Sniper2_ClientEntity_Actor *pxExecutorActor = Sniper2_ClientEntity_Actor::FindEntity(uExecutorGuid);
            if (pxExecutorActor == NULL) {

                Sniper2_ClientProjectile_GenericProjectile *pxProjSource = Sniper2_ClientProjectile_GenericProjectile::FindEntity(uExecutorGuid);
                if (pxProjSource != NULL) {


                    pxExecutorActor = Sniper2_ClientEntity_Actor::FindEntity(pxProjSource->GetOwnerGuid());

                    if (pxProjSource->GetTargetGuid() != uVictimGuid) {

                        eDeathType = SNIPER2_DT_GRENADE;

                    } else {

                        eDeathType = SNIPER2_DT_RIFLE;
                    }

                } else {

                    Sniper2_ClientEntity_Trap *pxTrap = Sniper2_ClientEntity_Trap::FindEntity(uExecutorGuid);
                    if (pxTrap != NULL) {

                        eDeathType = SNIPER2_DT_TRAP;

                        Sniper2_ClientEntity_PlayerInfo *pxAttackerPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(pxTrap->GetOwnerGuid());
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


                Sniper2_ClientEntity_PlayerInfo *pxExecutorPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(pxExecutorActor->GetPlayerInfoGuid());

                AddKilledMessage_PlayerKilledPlayer(pxExecutorPlayerInfo, pxVictimPlayerInfo, eDeathType);

            } else {


                AddKilledMessage_PlayerKilledPlayer(NULL, pxVictimPlayerInfo, eDeathType);
            }
        }
    }
}
// match: 0x017B0680
void Sniper2_Multiplayer_GameMessageSystem::AddConsoleCmdsAndVars()
{
    if (!Asura_CommandConsole::CmdExists(L"Multiplayer.GetSpamMessageByIndex")) {


        Asura_CommandConsole::AddCmd(L"Multiplayer.GetSpamMessageByIndex", GetSpamMessageByIndex);


        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageKillerIcon", GetKilledMessageKillerIcon);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageKillerName", GetKilledMessageKillerName);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageWeaponName", GetKilledMessageWeaponName);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageDeathIcon", GetKilledMessageDeathIcon);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageVictimIcon", GetKilledMessageVictimIcon);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageVictimName", GetKilledMessageVictimName);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageExtraInfo", GetKilledMessageExtraInfo);
        Asura_CommandConsole::AddCmd(L"Sniper2.Chat.KilledMessageHasExtraInfo", GetKilledMessageHasExtraInfo);
    }
}
