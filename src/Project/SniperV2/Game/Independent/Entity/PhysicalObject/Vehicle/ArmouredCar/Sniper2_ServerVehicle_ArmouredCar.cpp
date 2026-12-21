#include "Entity/PhysicalObject/Vehicle/ArmouredCar/Sniper2_ServerVehicle_ArmouredCar.h"
#include "Entity/PhysicalObject/Vehicle/ArmouredCar/Sniper2_ClientVehicle_ArmouredCar.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_Vehicle_Messages.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/Sniper2_Messages.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_HashedList.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Inventory/Sniper2_AmmoStore.h"
#include "Inventory/Groups/Sniper2_InventoryGroup_Weapons.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Entity/Sniper2_Entity_Classification.h"
















// data: 0x01E64D5C
Asura_Hashed_List<Sniper2_ServerVehicle_ArmouredCar> Sniper2_ServerVehicle_ArmouredCar::s_xList(2, false);















// match: 0x015F4480
Sniper2_ServerVehicle_ArmouredCar::Sniper2_ServerVehicle_ArmouredCar(unsigned short usClassification, unsigned int uGUID)
    : Asura_Entity_Server(usClassification, uGUID), Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED), PARENT(usClassification, uGUID), m_pxInventorySystem(NULL), m_uMainGunWeaponBP(0u), m_uSecondaryGunWeaponBP(0u), m_fMovementAngle(0.0f)
    , m_xTargetTurnDirection(Asura_Maths::ZeroVector3), m_xTurretAimDir(Asura_Maths::ZeroVector3), m_xAimDirection(Asura_Maths::ZeroVector3), m_fTimeToPlayTurretAnimUntil(0.0f), m_bTurretAnimDirectionIsLeft(false)
{
    s_xList.AddToList(this, true);
}


// match: 0x015F48B0
Sniper2_ServerVehicle_ArmouredCar::~Sniper2_ServerVehicle_ArmouredCar()
{
    s_xList.RemoveFromList(this);
}


// match: 0x015F49D0
void Sniper2_ServerVehicle_ArmouredCar::MakeClientUpdateMessage()
{
    Sniper2_Message_ArmouredCar_ClientUpdate xData;

    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Sniper2_Message_ArmouredCar_ClientUpdate), GetClassification(), &xData);

    if (pxMsg == NULL) {

        return;
    }

    xData.FillArmouredCar(*this);

    Send(pxMsg, 2);
}


// match: 0x015F4B20
Asura_Entity *Sniper2_ServerVehicle_ArmouredCar::Create(unsigned int uGUID)
{
    Sniper2_ServerVehicle_ArmouredCar *pxTruck = new Sniper2_ServerVehicle_ArmouredCar(SNIPER2_ENTITYCLASS_ARMOUREDCAR, uGUID);

    pxTruck->CreateAndInitialiseBrain();

    return pxTruck;
}


// match: 0x015F4C50
void Sniper2_ServerVehicle_ArmouredCar::PostLoadInitialise()
{
    Sniper2_ServerEntity_Vehicle::PostLoadInitialise();

    if (!m_bIsDestroyed) {

        m_pxInventorySystem = new Sniper2_Inventory_System(*this);

        SetupInventory();

        if (m_pxInventorySystem != NULL) {

            m_pxInventorySystem->PostLoadInitialise();
        }
    }
}


// match: 0x015F4D60
void Sniper2_ServerVehicle_ArmouredCar::PreDestructionShutdown()
{
    Sniper2_ServerEntity_Vehicle::PreDestructionShutdown();

    if (m_pxInventorySystem != NULL) {

        delete m_pxInventorySystem;
        m_pxInventorySystem = NULL;
    }
}


// match: 0x015F4E20
void Sniper2_ServerVehicle_ArmouredCar::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    Sniper2_ServerEntity_Vehicle::InitialiseFromBlueprint(xBlueprint);

    InitialiseInventoryFromBlueprint(xBlueprint);
}


// match: 0x015F4E90
void Sniper2_ServerVehicle_ArmouredCar::SetupInventory()
{
    if (m_pxInventorySystem == NULL) {

        ASURA_ASSERT(false, "Failed to create inventory-system for this server-side actor.");
        return;
    }

    m_pxInventorySystem->Reset();
    m_pxInventorySystem->SetAsSlave();

    Sniper2_AmmoStore *pxAmmoStore = m_pxInventorySystem->GetAmmoStore();

    ASURA_ASSERT(pxAmmoStore, "Can't find Ammo Store");

    if (pxAmmoStore != NULL) {

        pxAmmoStore->ClearAllAmmoTypes();
    }




    Sniper2_InventoryGroup_Weapons *pxMainGunWeaponGroup = new Sniper2_InventoryGroup_Weapons(*m_pxInventorySystem, 0xA4EE0986);

    if (pxMainGunWeaponGroup != NULL) {

        if (m_uMainGunWeaponBP != 0u) {

            Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = Sniper2_InventoryWeapon_RangedWeapon::CreateWeaponFromBlueprint(m_uMainGunWeaponBP, *pxMainGunWeaponGroup);

            if (pxWeapon != NULL) {

                if (pxAmmoStore != NULL) {

                    pxAmmoStore->AddUnlimitedAmmo(pxWeapon->GetAmmoType());
                }
            }
        }

        pxMainGunWeaponGroup->AutoSetDefaultWeapon();
        pxMainGunWeaponGroup->SetCurrentItemToDefaultItem(true);
    }


    Sniper2_InventoryGroup_Weapons *pxSecondaryGunWeaponGroup = new Sniper2_InventoryGroup_Weapons(*m_pxInventorySystem, 0xD0CDC21C);

    if (pxSecondaryGunWeaponGroup != NULL) {

        if (m_uSecondaryGunWeaponBP != 0u) {

            Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = Sniper2_InventoryWeapon_RangedWeapon::CreateWeaponFromBlueprint(m_uSecondaryGunWeaponBP, *pxSecondaryGunWeaponGroup);

            if (pxWeapon != NULL) {

                if (pxAmmoStore != NULL) {

                    pxAmmoStore->AddUnlimitedAmmo(pxWeapon->GetAmmoType());
                }
            }
        }

        pxSecondaryGunWeaponGroup->AutoSetDefaultWeapon();
        pxSecondaryGunWeaponGroup->SetCurrentItemToDefaultItem(true);
    }
}


// match: 0x015F51F0
void Sniper2_ServerVehicle_ArmouredCar::InitialiseInventoryFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    Asura_Value xValue;

    if (xBlueprint.GetParameterValueByHashID(0xE8B0EDFC, xValue)) {

        m_uMainGunWeaponBP = xValue.GetHashIDValue();
    }

    if (xBlueprint.GetParameterValueByHashID(0x38C3B11, xValue)) {

        m_uSecondaryGunWeaponBP = xValue.GetHashIDValue();
    }
}



// match: 0x015F52F0
void Sniper2_ServerVehicle_ArmouredCar::TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient)
{
    if (m_bIsDestroyed) {

        return;
    }

    Sniper2_ServerEntity_Vehicle::TakeDamageExtended(xDamage, bForceFatal, bSendMessageToClient);

    if (m_bIsDestroyed) {

        if (m_pxInventorySystem != NULL) {

            delete m_pxInventorySystem;
            m_pxInventorySystem = NULL;
        }
    }
}


// match: 0x015F53F0
unsigned int Sniper2_ServerVehicle_ArmouredCar::GetNumberOfFuelCaps() const
{
    return 6u;
}


// match: 0x015F5430
unsigned int Sniper2_ServerVehicle_ArmouredCar::GetCapHash(unsigned int uIndex) const
{
    Sniper2_ClientVehicle_ArmouredCar *pxClientCar = Sniper2_ClientVehicle_ArmouredCar::FindEntity(GetGuid());

    if (pxClientCar != NULL) {

        switch (uIndex)
        {
        case 0: return pxClientCar->GetAttachmentID(Sniper2_ClientVehicle_ArmouredCar::ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_1); break;
        case 1: return pxClientCar->GetAttachmentID(Sniper2_ClientVehicle_ArmouredCar::ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_2); break;
        case 2: return pxClientCar->GetAttachmentID(Sniper2_ClientVehicle_ArmouredCar::ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_3); break;
        case 3: return pxClientCar->GetAttachmentID(Sniper2_ClientVehicle_ArmouredCar::ARMOURED_CAR_ATTACHMENT_FUELCAP_FRONT_4); break;
        case 4: return pxClientCar->GetAttachmentID(Sniper2_ClientVehicle_ArmouredCar::ARMOURED_CAR_ATTACHMENT_FUELCAP_BACK_LEFT); break;
        case 5: return pxClientCar->GetAttachmentID(Sniper2_ClientVehicle_ArmouredCar::ARMOURED_CAR_ATTACHMENT_FUELCAP_BACK_RIGHT); break;
        default: return 0;
        }
    }

    return 0;
}


// match: 0x015F5620
void Sniper2_ServerVehicle_ArmouredCar::OnEntityActivate()
{
    Sniper2_ServerEntity_Vehicle::OnEntityActivate();

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->Activate();
    }
}


// match: 0x015F5690
void Sniper2_ServerVehicle_ArmouredCar::OnEntityDeactivate()
{
    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->Deactivate();
        m_pxInventorySystem->Update();
    }

    Sniper2_ServerEntity_Vehicle::OnEntityDeactivate();
}


// match: 0x015F5710
bool Sniper2_ServerVehicle_ArmouredCar::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case SNIPER2_MSGID_ITEM_BEGIN_USING:
    case SNIPER2_MSGID_ITEM_BEGIN_IDLING:
        {

            if (m_pxInventorySystem != NULL) {

                m_pxInventorySystem->HandleMessage(pxMessage);
            }
            return true;
        }

    default:

        return Sniper2_ServerEntity_Vehicle::HandleMessage(pxMessage);
    }


}


// match: 0x015F57D0
void Sniper2_ServerVehicle_ArmouredCar::Update()
{
    Sniper2_ServerEntity_Vehicle::Update();

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->Update();
    }
}


// match: 0x015F5840
void Sniper2_ServerVehicle_ArmouredCar::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 0u;

    xStream >> uVersion;

    Sniper2_ServerEntity_Vehicle::ReadFromChunkStream(xStream);
}


// match: 0x015F58F0
void Sniper2_ServerVehicle_ArmouredCar::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_TRUCK_CHUNK_VERSION;

    Sniper2_ServerEntity_Vehicle::WriteToChunkStream(xStream);
}











// match: 0x015F5960
void Sniper2_ServerVehicle_ArmouredCar::GetTurretPivotPosition(Asura_Vector_3 &xPosition) const
{
    if (!GetWorldSpaceMarkerPoint(0x11147152, &xPosition, NULL)) {

        xPosition = GetPosition() + GetOrientation().GetColumn1() * 1.5f;
    }
}


// match: 0x015F5A90
Sniper2_InventoryWeapon_RangedWeapon *Sniper2_ServerVehicle_ArmouredCar::GetMainGun()
{
    if (GetInventorySystem()) {

        Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(GetInventorySystem()->GetGroup(0xA4EE0986));

        if (pxWeaponGroup != NULL) {

            Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(pxWeaponGroup->GetCurrentInventoryItem());

            if (pxWeapon != NULL) {

                return pxWeapon;
            }
        }
    }

    return NULL;
}


// match: 0x015F5B50
unsigned int Sniper2_ServerVehicle_ArmouredCar::CountPassengers() const
{
    return 2u;
}


// match: 0x015F5B90
Sniper2_InventoryWeapon_RangedWeapon *Sniper2_ServerVehicle_ArmouredCar::GetSecondaryGun()
{
    if (GetInventorySystem()) {

        Sniper2_InventoryGroup_Weapons *pxWeaponGroup = static_cast<Sniper2_InventoryGroup_Weapons *>(GetInventorySystem()->GetGroup(0xD0CDC21C));

        if (pxWeaponGroup != NULL) {

            Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = static_cast<Sniper2_InventoryWeapon_RangedWeapon *>(pxWeaponGroup->GetCurrentInventoryItem());

            if (pxWeapon != NULL) {

                return pxWeapon;
            }
        }
    }

    return NULL;
}


// match: 0x015F5C50
void Sniper2_ServerVehicle_ArmouredCar::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    Sniper2_ServerEntity_Vehicle::WriteToClientCreateStream(xStream);

    xStream << m_fTimeToPlayTurretAnimUntil;
    xStream << m_bTurretAnimDirectionIsLeft;

    if (!m_bIsDestroyed) {

        if (m_pxInventorySystem != NULL) {

            m_pxInventorySystem->WriteToClientCreateStream(xStream);
        }
    }
}


// match: 0x015F5D10
unsigned int Sniper2_ServerVehicle_ArmouredCar::GetInitialStateForDestroyedContainer(bool bFuelCapKill, unsigned int uFuelCapIndex)
{
    if (GetBlueprint() == NULL) {

        return 0u;
    }

    if (bFuelCapKill) {

        if (uFuelCapIndex == 4) {

            return GetBlueprint()->GetParameterAsHash(0x15FB245A, 0u);
        }
        else if (uFuelCapIndex == 5) {

            return GetBlueprint()->GetParameterAsHash(0xA9BFC829, 0u);
        }
        else {

            return GetBlueprint()->GetParameterAsHash(0xA91AE436, 0u);
        }
    }
    else {

        return GetBlueprint()->GetParameterAsHash(0x8B12535E, 0u);
    }
}
