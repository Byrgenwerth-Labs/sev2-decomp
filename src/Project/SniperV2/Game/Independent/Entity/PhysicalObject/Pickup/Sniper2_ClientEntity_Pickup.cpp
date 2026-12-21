#include "Entity/PhysicalObject/Pickup/Sniper2_ClientEntity_Pickup.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_Pickup_Messages.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_ServerEntity_Pickup.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Inventory/Items/Sniper2_InventoryItem_Trap.h"
#include "Inventory/Sniper2_InventoryItem_Messages.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Core/Asura_Hash.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Profile/Sniper2_PlayerProfile_Game.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_PosAndOriInterpolator.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Physics/Asura_Physics_Object.h"
















// data: 0x01E648BC
Asura_Hashed_List<Sniper2_ClientEntity_Pickup> Sniper2_ClientEntity_Pickup::s_xList(5, false);

// match: 0x015C94D0
Sniper2_ClientEntity_Pickup::Sniper2_ClientEntity_Pickup(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED)
    , Asura_ClientEntity_PhysicalObject(usClassification)
    , Sniper2_ClientEntity_PhysicalObject(usClassification)
    , Asura_ClientEntity_PickupObject(usClassification)
    , m_uAmmoBlueprintHash(0), m_uItemBlueprintHash(0), m_uWeaponBlueprintHash(0)
    , m_ePickupType(PICKUP_TYPE_UNSET), m_eWeaponType(SNIPER2_WT_UNSET), m_eItemType(PICKUP_ITEM_TYPE_UNSET)
    , m_uQuantity(0)
    , m_iGoldIndex(-1)
    , m_bCollected(false), m_bDropped(false), m_bCosmetic(false)
    , m_uPickUpSound(0), m_uPickUpSoundDirect(0)
    , m_uInfoPromptTextPage(0), m_uInfoPromptTextID(0)







{
    s_xList.AddToList(this, true);
}
// match: 0x015C9760
Sniper2_ClientEntity_Pickup::~Sniper2_ClientEntity_Pickup()
{
    s_xList.RemoveFromList(this);
}
// match: 0x015C98A0
void Sniper2_ClientEntity_Pickup::PostCreateInitialise()
{


    if (IsCrate() && !Asura_Network::IsServer() && m_pxDynamicObject == NULL) {






        const Asura_Vector_3 &xPosition = GetCurrentPosition();
        const Asura_Matrix_3x3 &xOrientation = GetCurrentOrientation();

        m_pxDynamicObject = Asura_Physics_Object::Create(ASURA_PHYSICS_OBJECT_STATIC);
        if (m_pxDynamicObject != NULL) {

            TeleportTo(xPosition, xOrientation);
            m_pxDynamicObject->SetAssociatedEntityGuid(GetGuid());


            const unsigned int uSkinHash = GetSkinInstance().GetSkinHashID();

            const Asura_Collision_Object *pxCollObj = NULL;
            if (uSkinHash != 0) {

                Asura_Hierarchy_Skin *pxSkin = Asura_Animation_System::GetSkinByHash(uSkinHash);


                if (pxSkin != NULL) {








                    pxCollObj = pxSkin->GetCollisionObject();
                }
            }


            ASURA_ASSERT(pxCollObj, "No collision objects available?");
            if (pxCollObj != NULL) {

                m_pxDynamicObject->SetCollisionObject(pxCollObj);
            }
        }
    }



    if (m_pxDynamicObject != NULL && m_pxDynamicObject->GetType() == ASURA_PHYSICS_OBJECT_STATIC) {


        delete m_pxPosAndOriInterpolator;
        m_pxPosAndOriInterpolator = NULL;
    }




    if (GetPickupType() == PICKUP_TYPE_GOLD && m_iGoldIndex >= 0 && Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetGoldFound(m_iGoldIndex)) {

        m_uPickupFlags |= 1;
        SetInvisibleFlag(IsHidden());
    }

    Asura_ClientEntity_PickupObject::PostCreateInitialise();
    Sniper2_ClientEntity_PhysicalObject::PostCreateInitialise();
}
// match: 0x015C9CC0
bool Sniper2_ClientEntity_Pickup::ShouldUseAttachment(unsigned int uIndex) const
{
    if (GetQuantity() > 0) {

        return true;
    }
    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    char szExtension[4];
    Asura_PrintfToBfr(szExtension, "%02d", 4, true, uIndex + 1);
    unsigned int uParameterHash = Asura_ConcatenateHashID(0xC6785237, szExtension);
    return pxBlueprint->GetParameterAsBool(uParameterHash, true);
}
// match: 0x015C9DD0
Asura_Entity *Sniper2_ClientEntity_Pickup::Create(const Asura_Message *pxMsg)
{
    ASURA_ASSERT(pxMsg->GetMsgID() == ASURA_MSG_CLIENTCREATE, "");
    ASURA_ASSERT(pxMsg->GetEntityClassification() == AsuraEntityClass_PickupObject, "");

    Sniper2_ClientEntity_Pickup *pxPickupObj = new Sniper2_ClientEntity_Pickup(AsuraEntityClass_PickupObject);

    pxPickupObj->HandleMessage(pxMsg);
    pxPickupObj->InitialiseInstancePositionAndOrientation();

    return pxPickupObj;
}
// match: 0x015C9FE0
bool Sniper2_ClientEntity_Pickup::HandleMessage(const Asura_Message *pxMsg)
{
    switch (pxMsg->GetMsgID()) {

    case 152: {

        const Sniper2_Message_Pickup_ClientUpdate *pxData = static_cast<const Sniper2_Message_Pickup_ClientUpdate *>(pxMsg->GetData());
        ProcessClientUpdate(pxData, pxMsg->GetSentTime(), true);
        return true;
    }


    case 153: {

        Sniper2_ClientEntity_PhysicalObject::HandleMessage(pxMsg);

        return true;
    }
    default:
        break;
    }
    return Asura_ClientEntity_PickupObject::HandleMessage(pxMsg) || Sniper2_ClientEntity_PhysicalObject::HandleMessage(pxMsg);


}
// match: 0x015CA110
void Sniper2_ClientEntity_Pickup::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime)
{
    Asura_ClientEntity_PickupObject::ReadFromClientCreateStream(xStream, fServerTime);
    Sniper2_ClientEntity_PhysicalObject::ReadFromClientCreateStream(xStream, fServerTime);

    xStream >> m_uAmmoBlueprintHash;
    xStream >> m_uItemBlueprintHash;
    xStream >> m_uWeaponBlueprintHash;

    int iPickupType;
    xStream >> iPickupType;
    m_ePickupType = static_cast<SNIPER2_PICKUP_TYPE>(iPickupType);

    int iWeaponType;
    xStream >> iWeaponType;
    m_eWeaponType = static_cast<SNIPER2_WEAPON_TYPE>(iWeaponType);

    int iItemType;
    xStream >> iItemType;
    m_eItemType = static_cast<SNIPER2_PICKUP_ITEM_TYPE>(iItemType);

    xStream >> m_uQuantity;

    xStream >> m_iGoldIndex;

    xStream >> m_uPickUpSound;
    xStream >> m_uPickUpSoundDirect;
    xStream >> m_uInfoPromptTextPage;
    xStream >> m_uInfoPromptTextID;
    xStream >> m_bDropped;
    xStream >> m_bCosmetic;
}


// match: 0x015CA350
void Sniper2_ClientEntity_Pickup::ProcessClientUpdate(const Sniper2_Message_Pickup_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri)
{


    if (GetPickupType() == PICKUP_TYPE_GOLD && m_iGoldIndex >= 0 && Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetGoldFound(m_iGoldIndex)) {

        Asura_UpdateMsgData_PickupObject xAsuraData = pxData->GetAsuraPickupData();
        xAsuraData.m_uPickupFlags |= 1;
        Asura_ClientEntity_PickupObject::ProcessClientUpdate(&xAsuraData);

    } else {

        Asura_ClientEntity_PickupObject::ProcessClientUpdate(&pxData->GetAsuraPickupData());
    }
    Sniper2_ClientEntity_PhysicalObject::ProcessClientUpdate(pxData, fServerTime, bProcessPosAndOri);
}
