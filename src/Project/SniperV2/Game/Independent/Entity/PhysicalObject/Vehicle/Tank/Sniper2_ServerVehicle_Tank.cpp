#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ServerVehicle_Tank.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ClientVehicle_Tank.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_Vehicle_Messages.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_StopVehicle.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves_AI.h"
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











// data: 0x01E64C80
Asura_Hashed_List<Sniper2_ServerVehicle_Tank> Sniper2_ServerVehicle_Tank::s_xList(2, false);



















// match: 0x015E79D0
Sniper2_ServerVehicle_Tank::Sniper2_ServerVehicle_Tank(unsigned short usClassification, unsigned int uGUID)
    : Asura_Entity_Server(usClassification, uGUID), Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED), PARENT(usClassification, uGUID), m_fTimeToPlayTurretAnimUntil(0.0f), m_bTurretAnimDirectionIsLeft(false), m_pxInventorySystem(NULL)
    , m_uMainGunWeaponBP(0u), m_uSecondaryGunWeaponBP(0u), m_xAimDirection(Asura_Maths::ZeroVector3), m_bStopForThreat(true), m_uCommanderGuid(ASURA_GUID_UNREGISTERED), m_bCommanderAdded(false), m_xMGAimDir(Asura_Maths::ZeroVector3)
    , m_xTurretAimDir(Asura_Maths::ZeroVector3), m_bDriverKilled(false), m_bCommanderIsEmerged(false)
{
    s_xList.AddToList(this, true);
}


// match: 0x015E7D30
Sniper2_ServerVehicle_Tank::~Sniper2_ServerVehicle_Tank()
{
    s_xList.RemoveFromList(this);
}


// match: 0x015E7E50
Asura_Entity *Sniper2_ServerVehicle_Tank::Create(unsigned int uGUID)
{
    Sniper2_ServerVehicle_Tank *pxTank = new Sniper2_ServerVehicle_Tank(SNIPER2_ENTITYCLASS_TANK, uGUID);

    pxTank->CreateAndInitialiseBrain();

    return pxTank;
}


// match: 0x015E7F80
void Sniper2_ServerVehicle_Tank::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    PARENT::InitialiseFromBlueprint(xBlueprint);

    InitialiseInventoryFromBlueprint(xBlueprint);
}


// match: 0x015E8010
void Sniper2_ServerVehicle_Tank::InitialiseInventoryFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    Asura_Value xValue;

    if (xBlueprint.GetParameterValueByHashID(0xE8B0EDFC, xValue)) {

        m_uMainGunWeaponBP = xValue.GetHashIDValue();
    }

    if (xBlueprint.GetParameterValueByHashID(0x38C3B11, xValue)) {

        m_uSecondaryGunWeaponBP = xValue.GetHashIDValue();
    }
}


// match: 0x015E8110
void Sniper2_ServerVehicle_Tank::PostLoadInitialise()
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

// match: 0x015E8230
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_ServerVehicle_Tank::PreDestructionShutdown()
{
    Sniper2_ServerEntity_Vehicle::PreDestructionShutdown();

    if (m_pxInventorySystem != NULL) {

        delete m_pxInventorySystem;
        m_pxInventorySystem = NULL;
    }
}


// match: 0x015E82F0
void Sniper2_ServerVehicle_Tank::OnEntityActivate()
{
    Sniper2_ServerEntity_Vehicle::OnEntityActivate();

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->Activate();
    }

    Sniper2_ServerEntity_Actor *pxCommander = Sniper2_ServerEntity_Actor::FindEntity(m_uCommanderGuid);

    if (pxCommander != NULL) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_ACTIVATE, 0u, 0, NULL);

        if (pxMessage != NULL) {

            pxMessage->SetToGuid(pxCommander->GetGuid());
            pxMessage->SetFromGuid(GetGuid());
            Asura_Network::Send(pxMessage, true, true);
        }
    }
}


// match: 0x015E8400
void Sniper2_ServerVehicle_Tank::OnEntityDeactivate()
{
    Sniper2_ServerEntity_Actor *pxCommander = Sniper2_ServerEntity_Actor::FindEntity(m_uCommanderGuid);

    if (pxCommander != NULL) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_DEACTIVATE, 0u, 0, NULL);
        pxMessage->SetToGuid(pxCommander->GetGuid());
        pxMessage->SetFromGuid(GetGuid());
        pxCommander->HandleMessage(pxMessage);
        Asura_Network::DestroyMessage(pxMessage);

        if (pxCommander->GetParentGuid() != ASURA_GUID_UNREGISTERED) {

            pxCommander->UnlinkFromParent();
        }
    }

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->Deactivate();
        m_pxInventorySystem->Update();
    }

    Sniper2_ServerEntity_Vehicle::OnEntityDeactivate();
}


// match: 0x015E85A0
void Sniper2_ServerVehicle_Tank::TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient)
{
    if (m_bIsDestroyed) {

        return;
    }

    unsigned int uAttachHash = xDamage.GetAttachmentID();

    if (uAttachHash == 0x5841BB6B) {

        Asura_Message *pxMsg = Asura_Network::CreateMessage(SNIPER2_MSGID_STOP_VEHICLE, sizeof(Sniper2_Message_StopVehicle), 0, NULL);

        Sniper2_Message_StopVehicle *pxData = static_cast<Sniper2_Message_StopVehicle *>(pxMsg->GetData());

        if (pxData != NULL) {

            pxData->SetWasSentFromCode(true);
        }

        HandleMessage(pxMsg);

        Asura_Network::DestroyMessage(pxMsg);

        m_bDriverKilled = true;
    }

    Sniper2_ServerEntity_Vehicle::TakeDamageExtended(xDamage, bForceFatal, bSendMessageToClient);

    if (m_bIsDestroyed) {

        if (m_pxInventorySystem != NULL) {

            delete m_pxInventorySystem;
            m_pxInventorySystem = NULL;
        }
    }
}


// match: 0x015E8750
void Sniper2_ServerVehicle_Tank::SetupInventory()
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


// match: 0x015E8AB0
Sniper2_InventoryWeapon_RangedWeapon *Sniper2_ServerVehicle_Tank::GetMainGun()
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


// match: 0x015E8B70
Sniper2_InventoryWeapon_RangedWeapon *Sniper2_ServerVehicle_Tank::GetSecondaryGun()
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


// match: 0x015E8C30
bool Sniper2_ServerVehicle_Tank::HandleMessage(const Asura_Message *pxMessage)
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

    case SNIPER2_MSGID_COMMANDER_EMERGE:
    case SNIPER2_MSGID_COMMANDER_UNEMERGE:
        {
            if (m_uCommanderGuid != ASURA_GUID_UNREGISTERED) {

                Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(m_uCommanderGuid);

                if (pxActor != NULL) {

                    Asura_Network::Forward(pxMessage, m_uCommanderGuid, GetGuid(), false, true);
                    Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
                }
            }

            return true;
        }
        break;

    default:

        return PARENT::HandleMessage(pxMessage);
    }

}


// match: 0x015E8E00
void Sniper2_ServerVehicle_Tank::Update()
{
    Sniper2_ServerEntity_Vehicle::Update();

    if (m_pxInventorySystem != NULL) {

        m_pxInventorySystem->Update();
    }

    if (!m_bCommanderAdded) {

        Sniper2_ClientVehicle_Tank *pxClient = Sniper2_ClientVehicle_Tank::FindEntity(GetGuid());

        if (pxClient != NULL) {

            bool bCommanderAvailable = false;

            Sniper2_ClientEntity_Actor *pxClientCommander = Sniper2_ClientEntity_Actor::FindEntity(m_uCommanderGuid);

            if (pxClientCommander != NULL) {

                bCommanderAvailable = true;
            }

            if (bCommanderAvailable) {

                AddCommander();
                m_bCommanderAdded = true;
            }
        }
    }
}


// match: 0x015E8F60
void Sniper2_ServerVehicle_Tank::AddCommander()
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint == NULL) {

        return;
    }

    Sniper2_ServerEntity_Actor *pxPassenger = Sniper2_ServerEntity_Actor::FindEntity(m_uCommanderGuid);

    if (pxPassenger == NULL) {

        ASURA_ASSERTF(false, "CreateAndAddPassenger() - Failed to find Passenger Actor.");
        return;
    }

    unsigned int uMountedMarkerPointHash = pxBlueprint->GetParameterAsHash(0xEC083DE0, 0u);

    pxPassenger->LinkToParent(GetGuid(), uMountedMarkerPointHash, true);

    Asura_Vector_3 xMarkerPos;
    Asura_Matrix_3x3 xMarkerOri;

    if (!GetWorldSpaceMarkerPoint(uMountedMarkerPointHash, &xMarkerPos, &xMarkerOri)) {

        return;
    }

    pxPassenger->SetVehicleGuid(GetGuid());


    if (pxPassenger->GetHealth() == 0.0f) {

        unsigned int uDeathIdleAnimHashID = 0u;

        if (pxPassenger->GetIsTankCommander()) {

            Asura_Blueprint *pxTankBlueprint = GetBlueprint();

            if (pxTankBlueprint != NULL) {

                uDeathIdleAnimHashID = pxTankBlueprint->GetParameterAsHash(0x0F7B099E, 0u);
            }
        }

        if (uDeathIdleAnimHashID != 0u) {

            Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(Sniper2_Message_VehicleDeathIdleFromCheckpoint), 0, NULL);

            if (pxMessage != NULL) {

                Sniper2_Message_VehicleDeathIdleFromCheckpoint *pxData = static_cast<Sniper2_Message_VehicleDeathIdleFromCheckpoint *>(pxMessage->GetData());

                if (pxData != NULL) {

                    pxData->m_uDeathIdleAnimHashID = uDeathIdleAnimHashID;
                    pxData->ClearFlags();
                    pxData->SetMoveID(Sniper2_Move_VehicleDeathIdleFromCheckPoint::GetStaticHash());
                    pxMessage->SetToGuid(2u);
                    pxMessage->SetFromGuid(pxPassenger->GetGuid());
                    Asura_Network::Send(pxMessage, true, true);
                }
            }
        }


    } else {

        unsigned int uIdleAnimHashID = pxBlueprint->GetParameterAsHash(0xE829CC5B, 0u);

        if (uIdleAnimHashID != 0u) {

            Asura_Message *pxTankCommanderMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_SET_TANK_COMMANDER_ANIMS, sizeof(Sniper2_Message_Set_Tank_Commander_Anims), 0, NULL);

            if (pxTankCommanderMessage != NULL) {

                Sniper2_Message_Set_Tank_Commander_Anims *pxMsgData = static_cast<Sniper2_Message_Set_Tank_Commander_Anims *>(pxTankCommanderMessage->GetData());

                if (pxMsgData != NULL) {

                    pxMsgData->m_uTankCommanderIdleAnim = pxBlueprint->GetParameterAsHash(0xE829CC5B, 0u);
                    pxMsgData->m_uTankCommanderEmergeAnim = pxBlueprint->GetParameterAsHash(0x7E90A1BA, 0u);
                    pxMsgData->m_uTankCommanderEmergedIdleAnim = pxBlueprint->GetParameterAsHash(0x17CADB88, 0u);
                    pxMsgData->m_uTankCommanderUnemergeAnim = pxBlueprint->GetParameterAsHash(0xCFA103D3, 0u);

                    pxTankCommanderMessage->SetToGuid(pxPassenger->GetGuid());
                    pxTankCommanderMessage->SetFromGuid(GetGuid());
                    Asura_Network::Send(pxTankCommanderMessage, true, true);
                }
            }

            Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(Sniper2_Msg_MoveStart), 0, NULL);

            if (pxMessage != NULL) {

                Sniper2_Msg_MoveStart *pxData = static_cast<Sniper2_Msg_MoveStart *>(pxMessage->GetData());

                if (pxData != NULL) {

                    pxData->ClearFlags();
                    pxData->SetMoveID(Sniper2_Move_TankCommanderIdle::GetStaticHash());
                    pxMessage->SetToGuid(pxPassenger->GetGuid());
                    pxMessage->SetFromGuid(GetGuid());
                    Asura_Network::Send(pxMessage, true, true);
                }
            }

            pxPassenger->SetIsTankCommander(true);
        }
    }
}


// match: 0x015E95D0
bool Sniper2_ServerVehicle_Tank::IsAPassenger(const unsigned int uGuid) const
{

    return uGuid == m_uCommanderGuid;
}
// match: 0x015E9620
unsigned int Sniper2_ServerVehicle_Tank::CountPassengers() const
{
    if (GetBlueprint() != NULL) {


        bool bCommanderDead = false;
        if (GetCommanderGuid() != ASURA_GUID_UNREGISTERED) {

            Sniper2_ServerEntity_Actor *pxCommander = Sniper2_ServerEntity_Actor::FindEntity(GetCommanderGuid());
            if (pxCommander != NULL && pxCommander->IsDead()) {

                bCommanderDead = true;
            }
        }

        unsigned int uAllegiance = GetBlueprint()->GetParameterAsHash(0x843F8D15, 0u);

        if (uAllegiance == 0xB587E586) {

            if (bCommanderDead) {

                return 4u;
            }

            return 5u;

        } else if (uAllegiance == 0x5CB7CF93) {

            if (bCommanderDead) {

                return 3u;
            }

            return 4u;
        }
    }

    return 0u;
}
// match: 0x015E9770
unsigned int Sniper2_ServerVehicle_Tank::GetNumberOfFuelCaps() const
{
    return 2u;
}
// match: 0x015E97B0
unsigned int Sniper2_ServerVehicle_Tank::GetCapHash(unsigned int uIndex) const
{
    Sniper2_ClientVehicle_Tank *pxClientTank = Sniper2_ClientVehicle_Tank::FindEntity(GetGuid());

    if (pxClientTank != NULL) {

        if (uIndex == 0u) {

            return pxClientTank->GetAttachmentID(Sniper2_ClientVehicle_Tank::TANK_ATTACHMENT_FUEL_CAP_LEFT);

        } else if (uIndex == 1u) {

            return pxClientTank->GetAttachmentID(Sniper2_ClientVehicle_Tank::TANK_ATTACHMENT_FUEL_CAP_RIGHT);
        }
    }
    return 0u;
}


// match: 0x015E98B0
void Sniper2_ServerVehicle_Tank::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 0u;

    xStream >> uVersion;

    Sniper2_ServerEntity_Vehicle::ReadFromChunkStream(xStream);

    if (uVersion <= 1u) {

        xStream >> m_bStopForThreat;
    }

    if (uVersion == 2u) {

        xStream >> m_bStopForThreat;
        xStream >> m_uCommanderGuid;
    }

    if (uVersion == 3u) {

        bool bDummy;
        xStream >> m_bStopForThreat;
        xStream >> m_uCommanderGuid;
        xStream >> bDummy;
    }

    if (uVersion == 4u) {

        bool bDummy;
        xStream >> m_bStopForThreat;
        xStream >> m_uCommanderGuid;
        xStream >> bDummy;
        xStream >> m_bDriverKilled;
    }

    if (uVersion == 5u) {

        bool bDummy;
        xStream >> m_bStopForThreat;
        xStream >> m_uCommanderGuid;
        xStream >> bDummy; // BUG: WriteToChunkStream writes no such bool in version 5
        xStream >> m_bDriverKilled;
        xStream >> m_bCommanderIsEmerged;
    }
}


// match: 0x015E9AE0
void Sniper2_ServerVehicle_Tank::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_TANK_CHUNK_VERSION;

    Sniper2_ServerEntity_Vehicle::WriteToChunkStream(xStream);

    xStream << m_bStopForThreat;
    xStream << m_uCommanderGuid;
    xStream << m_bDriverKilled;
    xStream << m_bCommanderIsEmerged;
}


// match: 0x015E9BA0
void Sniper2_ServerVehicle_Tank::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    Sniper2_ServerEntity_Vehicle::WriteToClientCreateStream(xStream);

    xStream << m_fTimeToPlayTurretAnimUntil;
    xStream << m_bTurretAnimDirectionIsLeft;
    xStream << m_bDriverKilled;

    if (!m_bIsDestroyed) {

        if (m_pxInventorySystem != NULL) {

            m_pxInventorySystem->WriteToClientCreateStream(xStream);
        }
    }
}


// match: 0x015E9C80
void Sniper2_ServerVehicle_Tank::GetTurretPivotPosition(Asura_Vector_3 &xPosition) const
{
    if (!GetWorldSpaceMarkerPoint(0x11147152, &xPosition, NULL)) {

        xPosition = GetPosition() + GetOrientation().GetColumn1() * 1.5f;
    }
}


// match: 0x015E9DB0
void Sniper2_ServerVehicle_Tank::MakeClientUpdateMessage()
{
    Sniper2_Message_Tank_ClientUpdate xData;
    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Sniper2_Message_Tank_ClientUpdate), GetClassification(), &xData);
    if (pxMsg == NULL) {

        return;
    }

    xData.FillTank(*this);

    Send(pxMsg, 2);
}


// match: 0x015E9F00
unsigned int Sniper2_ServerVehicle_Tank::GetInitialStateForDestroyedContainer(bool bFuelCapKill, unsigned int uFuelCapIndex)
{
    if (GetBlueprint() == NULL) {

        return 0u;
    }

    if (bFuelCapKill) {

        if (uFuelCapIndex == 0u) {

            return GetBlueprint()->GetParameterAsHash(0x15FB245A, 0u);

        } else {

            return GetBlueprint()->GetParameterAsHash(0xA9BFC829, 0u);
        }

    } else {

        return GetBlueprint()->GetParameterAsHash(0x8B12535E, 0u);
    }
}


// match: 0x015EA010
void Sniper2_ServerVehicle_Tank::KillPassengers(const Sniper2_EntityDamage_RequestVictim &xDamage)
{
    if (m_uCommanderGuid != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_Actor *pxPassenger = Sniper2_ServerEntity_Actor::FindEntity(m_uCommanderGuid);

        if (pxPassenger != NULL) {

            pxPassenger->m_bIsDestructible = true;

            Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_IS_INSIDE_EXPLODING_VEHICLE, 0u, 0, NULL);

            if (pxMessage != NULL) {

                pxMessage->SetFromGuid(pxPassenger->GetGuid());
                pxMessage->SetToGuid(2u);
                Asura_Network::Send(pxMessage, true, true);
            }
            Sniper2_EntityDamage_RequestVictim xNewDamage(0u, 0u,
                1000.0f,
                xDamage.GetAttackerGuid(),
                0u,
                Asura_Timers::GetServerAbsoluteTime(),
                pxPassenger->GetGuid(),
                Asura_Maths::ZeroVector3,
                Asura_Vector_3(0.0f, 0.0f, 1.0f),
                Asura_Vector_3(0.0f, -1.0f, 0.0f),
                0u, 0u,
                false, 0.0f,
                -1, ASURA_GUID_UNREGISTERED,
                -1, false,
                -1,
                false, false, false, false, 0u);

            pxPassenger->TakeDamageExtended(xNewDamage, true, true);
        }
    }
}
