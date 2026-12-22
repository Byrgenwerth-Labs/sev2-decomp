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
#include "Core/Asura_TextureManagement.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListBox.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
// data: 0x01A3A6F4
static float s_fSPAMBOX_MSG_TIME_INGAME = 5.0f;
// data: 0x01A3A6F8
static float s_fCHALLENGE_MSG_TIME = 5.0f;
// data: 0x01A3A6FC
static float s_fEXPERIENCE_MSG_TIME = 10.0f;
// data: 0x01A3A700
static float s_fBADGE_MSG_TIME = 5.0f;

// data: 0x01E6A7C8
Sniper2_Multiplayer_GameMessageSystem::Sniper2_SpamMsg_Lobby_Queue *Sniper2_Multiplayer_GameMessageSystem::s_pxSpamMessagesLobby = NULL;
// data: 0x01E6A7CC
Sniper2_Multiplayer_GameMessageSystem::Sniper2_SpamMsg_InGame_Queue *Sniper2_Multiplayer_GameMessageSystem::s_pxSpamMessagesInGame = NULL;
// data: 0x01E6A7D0
Sniper2_Multiplayer_GameMessageSystem::Sniper2_KilledMsg_Queue *Sniper2_Multiplayer_GameMessageSystem::s_pxKilledMessages = NULL;
// data: 0x01E6A7D4
bool Sniper2_Multiplayer_GameMessageSystem::s_bInitialised = false;






// data: 0x01E6A7F0
const Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon Sniper2_Multiplayer_GameMessageSystem::BlankMessageEntryIcon(0xB9C5B2C3);
// data: 0x01E6A804
const Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon Sniper2_Multiplayer_GameMessageSystem::DefaultTeam1MessageEntryIcon(0xB9C5B2C3, 0.375f, 0.125f, 0.5f, 0.25f);
// data: 0x01E6A818
const Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon Sniper2_Multiplayer_GameMessageSystem::DefaultTeam2MessageEntryIcon(0xB9C5B2C3, 0.25f, 0.125f, 0.375f, 0.25f);
// data: 0x01E6A82C
const Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon Sniper2_Multiplayer_GameMessageSystem::DefaultTeam3MessageEntryIcon(0xB9C5B2C3, 0.5f, 0.125f, 0.625f, 0.25f);
// data: 0x01E6A840
const Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon Sniper2_Multiplayer_GameMessageSystem::DefaultTeam4MessageEntryIcon(0xB9C5B2C3, 0.625f, 0.125f, 0.75f, 0.25f);


// data: 0x01E6A858
Asura_Collection_ArrayWrapper<wchar_t,71> Sniper2_Multiplayer_GameMessageSystem::s_aswzSpamMessageTempBuffer;
// data: 0x01E6A8E8
Asura_Collection_ArrayWrapper<wchar_t,12> Sniper2_Multiplayer_GameMessageSystem::s_aswzExtraInfoTempBuffer;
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
// match: 0x017B07B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Multiplayer_GameMessageSystem::CleanupMessageQueues() {

    if (s_pxKilledMessages != NULL) {

        delete s_pxKilledMessages;
        s_pxKilledMessages = NULL;
    }

    if (s_pxSpamMessagesInGame != NULL) {

        delete s_pxSpamMessagesInGame;
        s_pxSpamMessagesInGame = NULL;
    }

    if (s_pxSpamMessagesLobby != NULL) {

        delete s_pxSpamMessagesLobby;
        s_pxSpamMessagesLobby = NULL;
    }
}

// match: 0x017B0BA0
unsigned int Sniper2_Multiplayer_GameMessageSystem::GetSpamMessageSize()
{
    if (Sniper2_Core::GetGamestate() == SNIPER2_GAMESTATE_FRONT_END) {

        return (s_pxSpamMessagesLobby != NULL) ? s_pxSpamMessagesLobby->GetSize() : 0;
    }

    return (s_pxSpamMessagesInGame != NULL) ? s_pxSpamMessagesInGame->GetSize() : 0;
}
// match: 0x017B0C60
unsigned int Sniper2_Multiplayer_GameMessageSystem::GetSpamMessageCapacity()
{
    if (Sniper2_Core::GetGamestate() == SNIPER2_GAMESTATE_FRONT_END) {

        return (s_pxSpamMessagesLobby != NULL) ? s_pxSpamMessagesLobby->GetCapacity() : 0;
    }

    return (s_pxSpamMessagesInGame != NULL) ? s_pxSpamMessagesInGame->GetCapacity() : 0;
}
// match: 0x017B0D20
const Sniper2_Multiplayer_GameMessageSystem::SpamMessageEntry *Sniper2_Multiplayer_GameMessageSystem::GetSpamMessageEntry(unsigned int uIndex)
{
    if (Sniper2_Core::GetGamestate() == SNIPER2_GAMESTATE_FRONT_END) {

        return (s_pxSpamMessagesLobby != NULL) ? s_pxSpamMessagesLobby->GetOrderedData(uIndex) : NULL;
    }

    return (s_pxSpamMessagesInGame != NULL) ? s_pxSpamMessagesInGame->GetOrderedData(uIndex) : NULL;
}

// match: 0x017B0DF0
unsigned int Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageSize()
{
    return (s_pxKilledMessages != NULL) ? s_pxKilledMessages->GetSize() : 0;
}
// match: 0x017B0E70
unsigned int Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageCapacity()
{
    return (s_pxKilledMessages != NULL) ? s_pxKilledMessages->GetCapacity() : 0;
}
// match: 0x017B0EF0
const Sniper2_Multiplayer_GameMessageSystem::KilledMessageEntry *Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageEntry(unsigned int uIndex)
{
    return (s_pxKilledMessages != NULL) ? s_pxKilledMessages->GetOrderedData(uIndex) : NULL;
}

// match: 0x017B0F70
bool Sniper2_Multiplayer_GameMessageSystem::GetSpamMessageByIndex(unsigned int uMessageIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Returns the spam message based on the index passed into the spam message list");
        return true;

    } else {

        if (s_bInitialised && uMessageIndex < GetSpamMessageSize()) {

            const SpamMessageEntry *pxMessage = GetSpamMessageEntry(uMessageIndex);
            if (pxMessage != NULL) {

                if (pxMessage->m_fEntryTime > 0.0f) {

                    Asura_CommandConsole::PrintRaw(pxMessage->m_aswzSpamMessageBuffer.GetFront());
                    return true;

                } else {

                    ASURA_ASSERT(false, "Expired message got sorted into this list, shouldn't be happening");
                }
            }
        }
    }

    return false;
}

// match: 0x017B10C0
bool Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageKillerIcon(unsigned int uMessageIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Returns the killers icon based on the index passed into the killed message list");
        return true;

    } else {

        if (s_bInitialised && uMessageIndex < GetKilledMessageSize()) {

            const KilledMessageEntry *pxMessage = GetKilledMessageEntry(uMessageIndex);
            if (pxMessage != NULL) {

                if (pxMessage->m_fEntryTime > 0.0f) {


                    int iIconTexID = Asura_Texture_Management::GetIndexFromHashID(pxMessage->m_xKillerIcon.m_uTextureNameHash);
                    if (iIconTexID > -1) {

                        Asura_GUIMenu_ImageDesc xImageDesc(iIconTexID,
                                                           pxMessage->m_xKillerIcon.m_xTopLeftUV.u,
                                                           pxMessage->m_xKillerIcon.m_xTopLeftUV.v,
                                                           pxMessage->m_xKillerIcon.m_xBottomRightUV.u,
                                                           pxMessage->m_xKillerIcon.m_xBottomRightUV.v);
                        Asura_GUIMenu_Widget_ListBoxEntry::AddImageElementCallback(xImageDesc);
                        return true;

                    } else {

                        ASURA_ASSERT(false, "Icon texture could not be found");
                    }

                } else {

                    ASURA_ASSERT(false, "Expired message got sorted into this list, shouldn't be happening");
                }
            }
        }
    }

    return false;
}
// match: 0x017B1310
bool Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageKillerName(unsigned int uMessageIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Returns the killers name based on the index passed into the killed message list");
        return true;

    } else {

        if (s_bInitialised && uMessageIndex < GetKilledMessageSize()) {

            const KilledMessageEntry *pxMessage = GetKilledMessageEntry(uMessageIndex);
            if (pxMessage != NULL) {

                if (pxMessage->m_fEntryTime > 0.0f) {

                    Asura_CommandConsole::PrintRaw(pxMessage->m_aswzKillerNameBuffer.GetFront());
                    return true;

                } else {

                    ASURA_ASSERT(false, "Expired message got sorted into this list, shouldn't be happening");
                }
            }
        }
    }

    return false;
}
// match: 0x017B1460
bool Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageWeaponName(unsigned int uMessageIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Returns the killers name based on the index passed into the killed message list");
        return true;

    } else {

        if (s_bInitialised && uMessageIndex < GetKilledMessageSize()) {

            const KilledMessageEntry *pxMessage = GetKilledMessageEntry(uMessageIndex);
            if (pxMessage != NULL) {

                if (pxMessage->m_fEntryTime > 0.0f) {

                    Asura_CommandConsole::PrintRaw(pxMessage->m_aswzWeaponNameBuffer.GetFront());
                    return true;

                } else {

                    ASURA_ASSERT(false, "Expired message got sorted into this list, shouldn't be happening");
                }
            }
        }
    }

    return false;
}
// match: 0x017B15B0
bool Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageDeathIcon(unsigned int uMessageIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Returns the death icon based on the index passed into the killed message list");
        return true;

    } else {

        if (s_bInitialised && uMessageIndex < GetKilledMessageSize()) {

            const KilledMessageEntry *pxMessage = GetKilledMessageEntry(uMessageIndex);
            if (pxMessage != NULL) {

                if (pxMessage->m_fEntryTime > 0.0f) {


                    int iIconTexID = Asura_Texture_Management::GetIndexFromHashID(pxMessage->m_xDeathIcon.m_uTextureNameHash);
                    if (iIconTexID > -1) {

                        Asura_GUIMenu_ImageDesc xImageDesc(iIconTexID,
                                                           pxMessage->m_xDeathIcon.m_xTopLeftUV.u,
                                                           pxMessage->m_xDeathIcon.m_xTopLeftUV.v,
                                                           pxMessage->m_xDeathIcon.m_xBottomRightUV.u,
                                                           pxMessage->m_xDeathIcon.m_xBottomRightUV.v);
                        Asura_GUIMenu_Widget_ListBoxEntry::AddImageElementCallback(xImageDesc);
                        return true;

                    } else {

                        ASURA_ASSERT(false, "Icon texture could not be found");
                    }

                } else {

                    ASURA_ASSERT(false, "Expired message got sorted into this list, shouldn't be happening");
                }
            }
        }
    }

    return false;
}
// match: 0x017B1810
bool Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageVictimIcon(unsigned int uMessageIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Returns the victims icon based on the index passed into the killed message list");
        return true;

    } else {

        if (s_bInitialised && uMessageIndex < GetKilledMessageSize()) {

            const KilledMessageEntry *pxMessage = GetKilledMessageEntry(uMessageIndex);
            if (pxMessage != NULL) {

                if (pxMessage->m_fEntryTime > 0.0f) {


                    int iIconTexID = Asura_Texture_Management::GetIndexFromHashID(pxMessage->m_xVictimIcon.m_uTextureNameHash);
                    if (iIconTexID > -1) {

                        Asura_GUIMenu_ImageDesc xImageDesc(iIconTexID,
                                                           pxMessage->m_xVictimIcon.m_xTopLeftUV.u,
                                                           pxMessage->m_xVictimIcon.m_xTopLeftUV.v,
                                                           pxMessage->m_xVictimIcon.m_xBottomRightUV.u,
                                                           pxMessage->m_xVictimIcon.m_xBottomRightUV.v);
                        Asura_GUIMenu_Widget_ListBoxEntry::AddImageElementCallback(xImageDesc);
                        return true;

                    } else {

                        ASURA_ASSERT(false, "Icon texture could not be found");
                    }

                } else {

                    ASURA_ASSERT(false, "Expired message got sorted into this list, shouldn't be happening");
                }
            }
        }
    }

    return false;
}
// match: 0x017B1A70
bool Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageVictimName(unsigned int uMessageIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Returns the victims name based on the index passed into the killed message list");
        return true;

    } else {

        if (s_bInitialised && uMessageIndex < GetKilledMessageSize()) {

            const KilledMessageEntry *pxMessage = GetKilledMessageEntry(uMessageIndex);
            if (pxMessage != NULL) {

                if (pxMessage->m_fEntryTime > 0.0f) {

                    Asura_CommandConsole::PrintRaw(pxMessage->m_aswzVictimNameBuffer.GetFront());
                    return true;

                } else {

                    ASURA_ASSERT(false, "Expired message got sorted into this list, shouldn't be happening");
                }
            }
        }
    }

    return false;
}
// match: 0x017B1BC0
bool Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageExtraInfo(unsigned int uMessageIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Returns the extra info based on the index passed into the killed message list");
        return true;

    } else {

        if (s_bInitialised && uMessageIndex < GetKilledMessageSize()) {

            const KilledMessageEntry *pxMessage = GetKilledMessageEntry(uMessageIndex);
            if (pxMessage != NULL) {

                if (pxMessage->m_fEntryTime > 0.0f) {

                    Asura_CommandConsole::PrintRaw(pxMessage->m_aswzExtraInfoBuffer.GetFront());
                    return true;

                } else {

                    ASURA_ASSERT(false, "Expired message got sorted into this list, shouldn't be happening");
                }
            }
        }
    }

    return false;
}
// match: 0x017B1D10
bool Sniper2_Multiplayer_GameMessageSystem::GetKilledMessageHasExtraInfo(unsigned int uMessageIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Returns true if extra info is provided for the index passed into the killed message list");
        return true;

    } else {

        if (s_bInitialised && uMessageIndex < GetKilledMessageSize()) {

            const KilledMessageEntry *pxMessage = GetKilledMessageEntry(uMessageIndex);
            if (pxMessage != NULL) {

                if (pxMessage->m_fEntryTime > 0.0f) {

                    Asura_CommandConsole::PrintRaw((pxMessage->m_aswzExtraInfoBuffer[0] == 0) ? L"0" : L"1");
                    return true;

                } else {

                    ASURA_ASSERT(false, "Expired message got sorted into this list, shouldn't be happening");
                }
            }
        }
    }

    return false;
}

// match: 0x017B1E90
void Sniper2_Multiplayer_GameMessageSystem::SetDeathIcon(SNIPER2_DEATH_TYPE eDeathType, Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon &xDeathIcon)
{

    switch (eDeathType) {

        case SNIPER2_DT_SUICIDE:
            xDeathIcon.m_uTextureNameHash = 0xB9C5B2C3;
            xDeathIcon.m_xTopLeftUV.u = 0.0f;
            xDeathIcon.m_xTopLeftUV.v = 0.0f;
            xDeathIcon.m_xBottomRightUV.u = 0.25f;
            xDeathIcon.m_xBottomRightUV.v = 0.125f;
            break;

        case SNIPER2_DT_GRENADE:
            xDeathIcon.m_uTextureNameHash = 0xB9C5B2C3;
            xDeathIcon.m_xTopLeftUV.u = 0.25f;
            xDeathIcon.m_xTopLeftUV.v = 0.25f;
            xDeathIcon.m_xBottomRightUV.u = 0.5f;
            xDeathIcon.m_xBottomRightUV.v = 0.375f;
            break;

        case SNIPER2_DT_RIFLE:
            xDeathIcon.m_uTextureNameHash = 0xB9C5B2C3;
            xDeathIcon.m_xTopLeftUV.u = 0.0f;
            xDeathIcon.m_xTopLeftUV.v = 0.125f;
            xDeathIcon.m_xBottomRightUV.u = 0.25f;
            xDeathIcon.m_xBottomRightUV.v = 0.25f;
            break;

        case SNIPER2_DT_PISTOL:
            xDeathIcon.m_uTextureNameHash = 0xB9C5B2C3;
            xDeathIcon.m_xTopLeftUV.u = 0.0f;
            xDeathIcon.m_xTopLeftUV.v = 0.25f;
            xDeathIcon.m_xBottomRightUV.u = 0.25f;
            xDeathIcon.m_xBottomRightUV.v = 0.375f;
            break;
        case SNIPER2_DT_SHOTGUN:
            xDeathIcon.m_uTextureNameHash = 0xB9C5B2C3;
            xDeathIcon.m_xTopLeftUV.u = 0.0f;
            xDeathIcon.m_xTopLeftUV.v = 0.375f;
            xDeathIcon.m_xBottomRightUV.u = 0.25f;
            xDeathIcon.m_xBottomRightUV.v = 0.5f;
            break;

        case SNIPER2_DT_MACHINEGUN:
            xDeathIcon.m_uTextureNameHash = 0xB9C5B2C3;
            xDeathIcon.m_xTopLeftUV.u = 0.0f;
            xDeathIcon.m_xTopLeftUV.v = 0.5f;
            xDeathIcon.m_xBottomRightUV.u = 0.25f;
            xDeathIcon.m_xBottomRightUV.v = 0.625f;
            break;

        case SNIPER2_DT_OTHER:
            xDeathIcon.m_uTextureNameHash = 0xB9C5B2C3;
            xDeathIcon.m_xTopLeftUV.u = 0.0f;
            xDeathIcon.m_xTopLeftUV.v = 0.625f;
            xDeathIcon.m_xBottomRightUV.u = 0.25f;
            xDeathIcon.m_xBottomRightUV.v = 0.75f;
            break;

        case SNIPER2_DT_TRAP:
            xDeathIcon.m_uTextureNameHash = 0xB9C5B2C3;
            xDeathIcon.m_xTopLeftUV.u = 0.25f;
            xDeathIcon.m_xTopLeftUV.v = 0.375f;
            xDeathIcon.m_xBottomRightUV.u = 0.5f;
            xDeathIcon.m_xBottomRightUV.v = 0.5f;
            break;

        default:
            xDeathIcon = BlankMessageEntryIcon;

    }
}

// match: 0x017B2260
void Sniper2_Multiplayer_GameMessageSystem::AddSpamMessage(wchar_t *swzMessage)
{

    if (GetSpamMessageCapacity() == 0) {

        return;
    }

    SpamMessageEntry xSpamMessage;
    xSpamMessage.m_fEntryTime = Asura_Timers::GetServerAbsoluteTime();
    Asura_StringUtil::Copy(xSpamMessage.m_aswzSpamMessageBuffer.GetFront(), swzMessage, 71);


    if (Sniper2_Core::GetGamestate() == SNIPER2_GAMESTATE_FRONT_END) {

        if (s_pxSpamMessagesLobby != NULL) {

            s_pxSpamMessagesLobby->PushFrontForce(xSpamMessage);
        }

    } else {

        if (s_pxSpamMessagesInGame != NULL) {

            s_pxSpamMessagesInGame->PushFrontForce(xSpamMessage);
        }
    }

    return;
}
// match: 0x017B2470
void Sniper2_Multiplayer_GameMessageSystem::AddSpamMessage_PlayerTextMessage(const Asura_Chat_Text_Data &xMessage)
{
    const wchar_t *wszAppend = L"";
    Asura_PrintfToBfr(s_aswzSpamMessageTempBuffer.GetFront(), L"%s: %s%s", 71, false, xMessage.GetSenderName(), xMessage.GetText(), wszAppend);
    AddSpamMessage(s_aswzSpamMessageTempBuffer.GetFront());
}


// match: 0x017B2510
void Sniper2_Multiplayer_GameMessageSystem::AddKilledMessage(Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon &xKillerIcon, const wchar_t *swzKillerName, const wchar_t *swzWeaponName, Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon &xDeathIcon, Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon &xVictimIcon, const wchar_t *swzVictimName, const wchar_t *swzExtraInfo)
{

    if (GetKilledMessageCapacity() == 0) {

        return;
    }

    KilledMessageEntry xKilledMessage;
    xKilledMessage.m_fEntryTime = Asura_Timers::GetServerAbsoluteTime();

    xKilledMessage.m_xKillerIcon = xKillerIcon;
    Asura_StringUtil::Copy(xKilledMessage.m_aswzKillerNameBuffer.GetFront(), (swzKillerName != NULL) ? swzKillerName : L"\0", 32);
    Asura_StringUtil::Copy(xKilledMessage.m_aswzWeaponNameBuffer.GetFront(), (swzWeaponName != NULL) ? swzWeaponName : L"\0", 32);
    xKilledMessage.m_xDeathIcon = xDeathIcon;
    xKilledMessage.m_xVictimIcon = xVictimIcon;
    Asura_StringUtil::Copy(xKilledMessage.m_aswzVictimNameBuffer.GetFront(), (swzVictimName != NULL) ? swzVictimName : L"\0", 32);
    Asura_StringUtil::Copy(xKilledMessage.m_aswzExtraInfoBuffer.GetFront(), (swzExtraInfo != NULL) ? swzExtraInfo : L"\0", 12);


    if (s_pxKilledMessages != NULL) {

        s_pxKilledMessages->PushFrontForce(xKilledMessage);
    }

    return;
}
// match: 0x017B2970
void Sniper2_Multiplayer_GameMessageSystem::AddKilledMessage_PlayerKilledPlayer(const Sniper2_ClientEntity_PlayerInfo *pxPlayerInfoKiller, const Sniper2_ClientEntity_PlayerInfo *pxPlayerInfoVictim, SNIPER2_DEATH_TYPE eKillType)
{
    MessageEntryIcon xDeathIcon;
    SetDeathIcon(eKillType, xDeathIcon);

    MessageEntryIcon xKillerIcon = (pxPlayerInfoKiller != NULL) ? pxPlayerInfoKiller->GetPatchIcon() : BlankMessageEntryIcon;
    MessageEntryIcon xVictimIcon = (pxPlayerInfoVictim != NULL) ? pxPlayerInfoVictim->GetPatchIcon() : BlankMessageEntryIcon;

    const wchar_t *swzWeaponName = NULL;


    s_aswzExtraInfoTempBuffer[0] = 0;

    if (pxPlayerInfoKiller != NULL) {

        Sniper2_ClientEntity_Actor *pxKillerActor = Sniper2_ClientEntity_Actor::FindEntity(pxPlayerInfoKiller->GetPuppetGuid());
        Sniper2_ClientEntity_Actor *pxKillerVictim = Sniper2_ClientEntity_Actor::FindEntity(pxPlayerInfoVictim->GetPuppetGuid());
        if (pxKillerActor != NULL && pxKillerVictim != NULL) {

            Asura_Vector_3 xDist = pxKillerActor->GetCurrentPosition() - pxKillerVictim->GetCurrentPosition();
            float fDistance = xDist.Magnitude();
            if (fDistance > 0.0f && eKillType != SNIPER2_DT_TRAP) {

                Asura_PrintfToBfr(s_aswzExtraInfoTempBuffer.GetFront(), L"(%.1fm)", 12, true, fDistance);
            }

            const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = pxKillerActor->GetCurrentWeapon();
            if (pxWeapon != NULL) {

                swzWeaponName = pxWeapon->GetItemName();
            }
        }
    }





    AddKilledMessage(xKillerIcon, (pxPlayerInfoKiller != NULL) ? pxPlayerInfoKiller->GetPlayerName() : NULL, swzWeaponName, xDeathIcon, xVictimIcon, (pxPlayerInfoVictim != NULL) ? pxPlayerInfoVictim->GetPlayerName() : NULL, s_aswzExtraInfoTempBuffer.GetFront());
}






















// match: 0x017B3A50
template <typename T1, typename T2>
bool Sniper2_Message_Queue<T1, T2>::PopBack()
{
    if (IsEmpty()) {

        return false;
    }

    m_uSize--;

    if (!IsEmpty()) {

        Decrement(m_uBack);
    }

    return true;
}
// match: 0x017B37C0
template <typename T1, typename T2>
void Sniper2_Message_Queue<T1, T2>::PushFrontForce(const T2 &xMessageEntry)
{
    if (!IsEmpty()) {

        Decrement(m_uFront);
    }

    m_xMessageBuffer[m_uFront] = xMessageEntry;

    if (IsFull()) {

        Decrement(m_uBack);

    } else {

        m_uSize++;
    }
}






























// match: 0x017B3BC0
template <typename T1, typename T2>
T2 *Sniper2_Message_Queue<T1, T2>::GetBack()
{
    if (IsEmpty()) {

        return NULL;
    }

    return &m_xMessageBuffer[m_uBack];
}

































// match: 0x017B3890
template <typename T1, typename T2>
T2 *Sniper2_Message_Queue<T1, T2>::GetOrderedData(unsigned int uIndex)
{
    if (uIndex < GetSize()) {

        unsigned int uOrderedIndex = m_uFront;
        for (unsigned int uCounter = 0; uCounter < uIndex; uCounter++) {

            Increment(uOrderedIndex);
        }

        return &m_xMessageBuffer[uOrderedIndex];
    }

    return NULL;
}
// match: 0x017B4930
template <typename T1, typename T2>
void Sniper2_Message_Queue<T1, T2>::Increment(unsigned int &uIndex) const
{
    if (uIndex == GetCapacity() - 1) {

        uIndex = 0;

    } else {

        uIndex++;
    }
}
// match: 0x017B49B0
template <typename T1, typename T2>
void Sniper2_Message_Queue<T1, T2>::Decrement(unsigned int &uIndex) const
{
    if (uIndex == 0) {

        uIndex = GetCapacity() - 1;

    } else {

        uIndex--;
    }

}
