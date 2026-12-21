#include "Network/Sniper2_MessageBuffer.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_CollectionHelper_Iteration.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
#include "Core/Sniper2_Game_Core.h"
#include "Camera/Sniper2_Bullet_Camera.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_RequestVictim.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Network/Sniper2_Player.h"
#include "Entity/Sniper2_Messages.h"

// data: 0x01E66E5C
unsigned int Sniper2_MessageBuffer::s_uCurrentShotTicket = 0u;
// data: 0x01E66E60
bool Sniper2_MessageBuffer::s_bInitialised = false;













// data: 0x01E66E70
Asura_Collection_Vector<Sniper2_MessageBuffer::BufferedMessage> Sniper2_MessageBuffer::s_xMessageBuffer(32);


// match: 0x0167E310
// Sniper2_MessageBuffer::Initialise
void Sniper2_MessageBuffer::Initialise()
{
    Sniper2_MessageBuffer::s_bInitialised = true;
    Sniper2_MessageBuffer::s_uCurrentShotTicket = 0u;
}
// match: 0x0167E360
void Sniper2_MessageBuffer::Shutdown()
{
    if (Sniper2_MessageBuffer::s_bInitialised) {

        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_MessageBuffer::BufferedMessage> > xIterator = Sniper2_MessageBuffer::s_xMessageBuffer.GetBegin(); !xIterator.IsDone();) {
            Asura_Message *pxMsg;
            pxMsg = xIterator.GetData().m_pxMessage;
            if (pxMsg != NULL) {

                if (Asura_Network::IsNetworkInitialised()) {

                    Asura_Network::DestroyMessage(pxMsg);
                }
            }
            Sniper2_MessageBuffer::s_xMessageBuffer.Erase(xIterator);
        }
        Sniper2_MessageBuffer::s_bInitialised = false;
    }
}
// match: 0x0167E470
void Sniper2_MessageBuffer::Update()
{
    bool bBulletCamRunning = false;
    unsigned int uBulletCamShotTicket = 0u;
    const Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
    if (pxPlayer != NULL && pxPlayer->IsBulletCamActive()) {

        bBulletCamRunning = true;
        uBulletCamShotTicket = pxPlayer->GetBulletCamShotTicket();
    }
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_MessageBuffer::BufferedMessage> > xIterator = Sniper2_MessageBuffer::s_xMessageBuffer.GetBegin(); !xIterator.IsDone();) {

        bool bNeedToAdvance = true;
        Sniper2_MessageBuffer::BufferedMessage &xBufferedMessage = xIterator.GetData();
        xBufferedMessage.m_fDelay = xBufferedMessage.m_fDelay - Asura_Timers::GetGameTimeSlice();
        if (0.0f >= xBufferedMessage.m_fDelay) {

            if (!bBulletCamRunning || xBufferedMessage.m_uTicket != uBulletCamShotTicket) {

            Asura_Message *pxMsg = xIterator.GetData().m_pxMessage;
            if (pxMsg != NULL) {

                if (Asura_Network::IsNetworkInitialised()) {

                    Asura_Network::Send(pxMsg, true, true);
                }
            }
            Sniper2_MessageBuffer::s_xMessageBuffer.Erase(xIterator);

            bNeedToAdvance = false;
            }
        }
        if (bNeedToAdvance)

            xIterator.Next();
    }

}
// match: 0x0167E6C0
void Sniper2_MessageBuffer::Send(Asura_Message *pxMsg, float fDelay, unsigned int uPathIndex)
{
    if (Sniper2_MessageBuffer::s_xMessageBuffer.IsFull()) {

        ASURA_ASSERT(0, "Sniper2_MessageBuffer overflowed, message not delayed");
        fDelay = 0.0f;
    }
    if (0.0f >= fDelay) {

        if (Asura_Network::IsNetworkInitialised()) {

            Asura_Network::Send(pxMsg, true, true);
        }
        return;
    }
    Sniper2_MessageBuffer::BufferedMessage xBufferedMessage;
    xBufferedMessage.m_pxMessage = pxMsg;
    xBufferedMessage.m_fDelay = fDelay;
    xBufferedMessage.m_uPathIndex = uPathIndex;
    xBufferedMessage.m_uTicket = Sniper2_MessageBuffer::s_uCurrentShotTicket;
    Sniper2_MessageBuffer::s_xMessageBuffer.Insert(xBufferedMessage);
}
// match: 0x0167E840
unsigned int Sniper2_MessageBuffer::TakeShotTicket()
{
    if (Sniper2_MessageBuffer::s_uCurrentShotTicket == 0u) {

        Sniper2_MessageBuffer::s_uCurrentShotTicket = 1u;
    }
    return ++Sniper2_MessageBuffer::s_uCurrentShotTicket;
}
// match: 0x0167E8A0
void Sniper2_MessageBuffer::TriggerMessagesForPath(unsigned int uCompletedPathIndex, unsigned int uShotTicket)
{
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_MessageBuffer::BufferedMessage> > xIterator = Sniper2_MessageBuffer::s_xMessageBuffer.GetBegin(); !xIterator.IsDone();) {

        Sniper2_MessageBuffer::BufferedMessage &xBufferedMessage = xIterator.GetData();


        if (xBufferedMessage.m_uTicket == uShotTicket && xBufferedMessage.m_uPathIndex <= uCompletedPathIndex) {

            Asura_Message *pxMsg = xIterator.GetData().m_pxMessage;
            if (pxMsg != NULL) {

                if (Asura_Network::IsNetworkInitialised()) {

                    Asura_Network::Send(pxMsg, true, true);
                }
            }
            Sniper2_MessageBuffer::s_xMessageBuffer.Erase(xIterator);
        }
        else {

            xIterator.Next();
        }
    }
}
// match: 0x0167E9D0
void Sniper2_MessageBuffer::OnPathRemoved(unsigned int uPathIndex, unsigned int uShotTicket)
{
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_MessageBuffer::BufferedMessage> > xIterator = Sniper2_MessageBuffer::s_xMessageBuffer.GetBegin(); !xIterator.IsDone(); xIterator.Next()) {

        Sniper2_MessageBuffer::BufferedMessage &xBufferedMessage = xIterator.GetData();

        if (xBufferedMessage.m_uTicket == uShotTicket && xBufferedMessage.m_uPathIndex >= uPathIndex && xBufferedMessage.m_uPathIndex > 0u)



            xBufferedMessage.m_uPathIndex = xBufferedMessage.m_uPathIndex - 1;
    }

}
// match: 0x0167EAD0
void Sniper2_MessageBuffer::RemoveMessage(unsigned short usMsgID, unsigned int uShotTicket, unsigned int uPathIndex)
{
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_MessageBuffer::BufferedMessage> > xIterator = Sniper2_MessageBuffer::s_xMessageBuffer.GetBegin(); !xIterator.IsDone();) {

        Sniper2_MessageBuffer::BufferedMessage &xBufferedMessage = xIterator.GetData();


        if (xBufferedMessage.m_uTicket == uShotTicket && (uPathIndex == 0u || xBufferedMessage.m_uPathIndex == uPathIndex) && xBufferedMessage.m_pxMessage->GetMsgID() == usMsgID) {

            Asura_Network::DestroyMessage(xBufferedMessage.m_pxMessage);
            Sniper2_MessageBuffer::s_xMessageBuffer.Erase(xIterator);
        }
        else {

            xIterator.Next();
        }
    }
}
// match: 0x0167EBF0
void Sniper2_MessageBuffer::TriggerLocalOnlyBulletcamInitialMessages(unsigned int uShotTicket)
{
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_MessageBuffer::BufferedMessage> > xIterator = Sniper2_MessageBuffer::s_xMessageBuffer.GetBegin(); !xIterator.IsDone();) {

        Sniper2_MessageBuffer::BufferedMessage &xBufferedMessage = xIterator.GetData();


        if (xBufferedMessage.m_uTicket == uShotTicket) {

            Asura_Message *pxMsg = xIterator.GetData().m_pxMessage;
            if (pxMsg != NULL) {

                switch (pxMsg->GetMsgID()) {
                case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENTITY:
                case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENTITY_COMPRESSED:
                default:
                    if (Asura_Network::IsNetworkInitialised()) {

                        Asura_Network::Send(pxMsg, true, true);
                    }
                    Sniper2_MessageBuffer::s_xMessageBuffer.Erase(xIterator);
                    break;


                case SNIPER2_MSGID_ENTITYDAMAGE_REQUEST_VICTIM:
                case SNIPER2_MSGID_ENTITYDAMAGE_REQUEST_VICTIM_COMPRESSED: {

                    Sniper2_EntityDamage_RequestVictim xDamage;
                    Sniper2_Message_EntityDamage_RequestVictim::Receive(xDamage, pxMsg->GetData());

                    const Sniper2_ClientEntity_Actor *pxActorTarget = Sniper2_ClientEntity_Actor::FindEntity(xDamage.GetEntityToDamage());
                    if (pxActorTarget != NULL) {

                        if (Asura_Network::IsNetworkInitialised()) {

                            Asura_Network::Send(pxMsg, true, true);
                        }
                        Sniper2_MessageBuffer::s_xMessageBuffer.Erase(xIterator);
                    }
                    else

                        xIterator.Next();

                }
                break;




                case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_EXIT_TO_ENTITY_COMPRESSED:
                case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_EXIT_TO_ENTITY: {
                    const Sniper2_ClientEntity_Actor *pxActorTarget = Sniper2_ClientEntity_Actor::FindEntity(pxMsg->GetToGuid());
                    if (pxActorTarget != NULL) {

                        if (Asura_Network::IsNetworkInitialised()) {

                            Asura_Network::Send(pxMsg, true, true);
                        }
                        Sniper2_MessageBuffer::s_xMessageBuffer.Erase(xIterator);
                    }
                    else

                        xIterator.Next();

                }
                break;




                case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENVIRONMENT:
                case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENVIRONMENT_COMPRESSED:
                    Asura_Message *pxNewMessage = Asura_Network::DuplicateMessage(pxMsg, false);
                    if (pxNewMessage != NULL) {

                        pxNewMessage->SetToGuid(Sniper2_Game_Core::FindOtherPlayerGuid());
                        Asura_Network::Send(pxNewMessage, true, true);
                    }

                    pxMsg->SetToGuid(Sniper2_Game_Core::GetPlayerGuid());
                    xIterator.Next();
                    break;
                }
            }
        }

        else {

            xIterator.Next();
        }
    }
}
