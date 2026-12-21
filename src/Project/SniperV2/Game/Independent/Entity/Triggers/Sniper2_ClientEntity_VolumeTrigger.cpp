#include "Entity/Triggers/Sniper2_ClientEntity_VolumeTrigger.h"
#include "Animation/Asura_Animation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Sniper2_Game_Core.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Trap/Sniper2_ClientEntity_TripMine.h"
#include "Inventory/Items/Sniper2_InventoryItem_TripMine.h"
#include "Network/Asura_Message.h"
#include "Animation/Asura_Hierarchy.h"






















// data: 0x01E63FF0
Asura_Hashed_List<Sniper2_ClientEntity_VolumeTrigger> Sniper2_ClientEntity_VolumeTrigger::s_xList(3, false);

// match: 0x01522960
Sniper2_ClientEntity_VolumeTrigger::Sniper2_ClientEntity_VolumeTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid)
    , Asura_ClientEntity_VolumeTrigger(usClassification, uGuid)
    , m_uTriggerTypeFlags(0u)
{
    s_xList.AddToList(this, true);
}


// match: 0x01522AC0
Sniper2_ClientEntity_VolumeTrigger::~Sniper2_ClientEntity_VolumeTrigger()
{
    s_xList.RemoveFromList(this);
}


// match: 0x01522B70
Asura_Entity *Sniper2_ClientEntity_VolumeTrigger::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "No message to create from!");
    if (pxMessage == NULL)
    {
        return NULL;
    }
    ASURA_ASSERT(pxMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "can only create from create message");
    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE)
    {
        return NULL;
    }
    Sniper2_ClientEntity_VolumeTrigger *pxTrigger = new Sniper2_ClientEntity_VolumeTrigger(78, pxMessage->GetFromGuid());
    if (pxTrigger != NULL)
    {
        pxTrigger->HandleMessage(pxMessage);
    }

    return pxTrigger;
}


// match: 0x01522DA0
void Sniper2_ClientEntity_VolumeTrigger::Update()
{
    PARENT::Update();
}
// match: 0x01522E00
// stop: temp layout: $T wrap shifts 2 temporary slots (tool BLOCKED: no room above)
bool Sniper2_ClientEntity_VolumeTrigger::IsVolumeOccupied()
{
    if (m_uTriggerTypeFlags & 0x400)
    {
        Sniper2_ClientEntity_Actor *pxLocalPlayer = Sniper2_Game_Core::GetPlayerActor();
        if (pxLocalPlayer != NULL)
        {
            Sniper2_Inventory_Item *pxItem = pxLocalPlayer->GetCurrentItem();
            if (pxItem != NULL && pxItem->GetWeaponType() == SNIPER2_WT_TRIPMINE)
            {
                Sniper2_InventoryItem_TripMine *pxTripMine = static_cast<Sniper2_InventoryItem_TripMine *>(pxItem);
                Asura_Animation *pxTempMine = pxTripMine->GetTemporaryMine();
                if (pxTempMine != NULL)
                {
                    if (Contains(pxTempMine->GetPosition()))
                    {
                        return true;
                    }
                }
            }
        }

        Asura_Hashed_List_It<Sniper2_ClientEntity_TripMine> xIterator(Sniper2_ClientEntity_TripMine::GetList(), true);
        while (!xIterator.Done())
        {
            Sniper2_ClientEntity_TripMine *pxTripMine = xIterator.GetCurrent();
            if (pxTripMine != NULL)
            {
                Asura_Vector_3 xEndPos;
                pxTripMine->GetWireEndPosition(xEndPos);
                if (Contains(xEndPos))
                {
                    return true;
                }
            }
            xIterator.Next();
        }

        return false;
    }

    return PARENT::IsVolumeOccupied();
}







// match: 0x01523090
void Sniper2_ClientEntity_VolumeTrigger::ReadFromClientCreateStream(Asura_Chunk_Stream &xStream)
{
    PARENT::ReadFromClientCreateStream(xStream);
    xStream >> m_uTriggerTypeFlags;
}
