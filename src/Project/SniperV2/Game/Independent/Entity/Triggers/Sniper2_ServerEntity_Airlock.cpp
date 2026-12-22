#include "Entity/Triggers/Sniper2_ServerEntity_Airlock.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"























// data: 0x01E64028
Asura_Hashed_List<Sniper2_ServerEntity_Airlock> Sniper2_ServerEntity_Airlock::s_xList(3, false);




// match: 0x015241F0
Sniper2_ServerEntity_Airlock::Sniper2_ServerEntity_Airlock(unsigned int uGuid)
    : Asura_ServerEntity_VolumeTrigger(SNIPER2_ENTITYCLASS_AIRLOCK, uGuid), m_xDirection(0.0f, 0.0f, 1.0f), m_bBlocker(false), m_bReversed(false)
{
    s_xList.AddToList(this, true);
}
// match: 0x01524460
Sniper2_ServerEntity_Airlock::~Sniper2_ServerEntity_Airlock()
{
    s_xList.RemoveFromList(this);
}
// match: 0x015244D0
Asura_Entity *Sniper2_ServerEntity_Airlock::Create(unsigned int uGuid)
{
    Sniper2_ServerEntity_Airlock *pxEntity = new Sniper2_ServerEntity_Airlock(uGuid);
    pxEntity->m_bTriggersOnClient = true;

    return pxEntity;
}
// match: 0x01524590
void Sniper2_ServerEntity_Airlock::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uVersion = uCHUNK_VERSION;
    xStream << uVersion;

    Asura_ServerEntity_VolumeTrigger::WriteToChunkStream(xStream);

    xStream << m_xDirection;
    xStream << m_bBlocker;
    xStream << m_bReversed;
}
// match: 0x01524640
void Sniper2_ServerEntity_Airlock::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{

    Asura_ServerEntity_VolumeTrigger::WriteToClientCreateStream(xStream);

    xStream << m_xDirection;
    xStream << m_bBlocker;
    xStream << m_bReversed;
}
// match: 0x015246E0
void Sniper2_ServerEntity_Airlock::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 0u;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= uCHUNK_VERSION, "Unexpected version for Sniper2 airlock");

    Asura_ServerEntity_VolumeTrigger::ReadFromChunkStream(xStream);

    xStream >> m_xDirection;
    if (uVersion >= 1u) {

        xStream >> m_bBlocker;
    }
    xStream >> m_bReversed;
}
// match: 0x01524830
bool Sniper2_ServerEntity_Airlock::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage != NULL) {
#pragma warning(disable : 4065) // target has a switch with only a default
        switch (pxMessage->GetMsgID()) {
        default:
            break;
        }
    }




    return Asura_ServerEntity_Activatable::HandleMessage(pxMessage);
}
// match: 0x015248B0
void Sniper2_ServerEntity_Airlock::OnTrigger()
{
    if (!m_bHasAlreadyTriggered) {

        m_bReversed = true;
        Asura_ServerEntity_Trigger::OnTrigger();

        m_bHasAlreadyTriggered = 1;

        Asura_Message *pxMessage = Asura_Network::CreateMessage(5, 0u, 0, NULL);
        if (pxMessage != NULL) {

            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, 2u);
        }
    }
}
// match: 0x01524970
void Sniper2_ServerEntity_Airlock::OnUnTrigger()
{
    if (m_bHasAlreadyTriggered) {

        Asura_ServerEntity_VolumeTrigger::OnUnTrigger();

        m_bHasAlreadyTriggered = 0;

        Asura_Message *pxMessage = Asura_Network::CreateMessage(10, 0u, 0, NULL);
        if (pxMessage != NULL) {

            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, 2u);
        }
    }
}
// match: 0x01524A20
bool Sniper2_ServerEntity_Airlock::ShouldTrigger()
{
    if (m_bReversed || m_bBlocker) {

        return false;
    }

    bool bOccupied = false;
    Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);
    while (!xIt.Done()) {

        const Sniper2_ServerEntity_PlayerInfo *pxPlayer = xIt.GetCurrent();
        xIt.Next();

        Sniper2_ServerEntity_Actor *pxPlayerEntity = pxPlayer->GetPuppet();
        if (pxPlayerEntity != NULL) {

            if (!Contains(pxPlayerEntity->GetPosition())) {

                return false;

            } else {

                bOccupied = true;
            }
        }
    }
    return bOccupied;
}
// match: 0x01524BD0
bool Sniper2_ServerEntity_Airlock::ShouldUnTrigger()
{
    return false;
}
