#include "Entity/PhysicalObject/Vehicle/Truck/Sniper2_ServerVehicle_Truck.h"
#include "Entity/PhysicalObject/Vehicle/Truck/Sniper2_ClientVehicle_Truck.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_Vehicle_Messages.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/Sniper2_Messages.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Axon_Messages.h"
#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Entity/Sniper2_Entity_Classification.h"









// data: 0x01E64CF0
Asura_Hashed_List<Sniper2_ServerVehicle_Truck> Sniper2_ServerVehicle_Truck::s_xList(2, false);









// match: 0x015EDEF0
Sniper2_ServerVehicle_Truck::Sniper2_ServerVehicle_Truck(unsigned short usClassification, unsigned int uGUID)
    : Asura_Entity_Server(usClassification, uGUID), Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED), PARENT(usClassification, uGUID), m_fMovementAngle(0.0f)
    , m_xTargetTurnDirection(Asura_Maths::ZeroVector3), m_bPassengersAdded(false), m_bShouldDismountPassengersOnThreat(false), m_bDismountPassengersRequested(false), m_bDriverHasDismounted(false)
{
    for (unsigned int u = 0; u < 8; ++u)
    {
        m_auPassengerGuids[u] = ASURA_GUID_UNREGISTERED;
    }

    s_xList.AddToList(this, true);
}


// match: 0x015EE240
Sniper2_ServerVehicle_Truck::~Sniper2_ServerVehicle_Truck()
{
    s_xList.RemoveFromList(this);
}


// match: 0x015EE360
void Sniper2_ServerVehicle_Truck::MakeClientUpdateMessage()
{
    Sniper2_Message_Truck_ClientUpdate xData;

    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Sniper2_Message_Truck_ClientUpdate), GetClassification(), &xData);

    if (pxMsg == NULL) {

        return;
    }

    xData.FillTruck(*this);

    Send(pxMsg, 2);
}


// match: 0x015EE490
Asura_Entity *Sniper2_ServerVehicle_Truck::Create(unsigned int uGUID)
{
    Sniper2_ServerVehicle_Truck *pxTruck = new Sniper2_ServerVehicle_Truck(SNIPER2_ENTITYCLASS_TRUCK, uGUID);

    pxTruck->CreateAndInitialiseBrain();

    return pxTruck;
}


// match: 0x015EE5C0
void Sniper2_ServerVehicle_Truck::PostLoadInitialise()
{
    Sniper2_ServerEntity_Vehicle::PostLoadInitialise();
}


// match: 0x015EE620
void Sniper2_ServerVehicle_Truck::DetachPassengers()
{
    for (unsigned int u = 0; u < 8; ++u) {

        Sniper2_ServerEntity_Actor *pxPassenger = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengerGuids[u]);

        if (pxPassenger != NULL && pxPassenger->GetParentGuid() != ASURA_GUID_UNREGISTERED) {

            pxPassenger->UnlinkFromParent();
        }
    }
}


// match: 0x015EE6F0
void Sniper2_ServerVehicle_Truck::AttachPassengers()
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint == NULL) {

        return;
    }

    unsigned int uPassengersBPHashID = pxBlueprint->GetParameterAsHash(0x8C67E927, 0u);

    Asura_Blueprint *pxPassengersBP = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uPassengersBPHashID);

    if (pxPassengersBP == NULL) {

        return;
    }

    for (unsigned int u = 0; u < 8; ++u) {

        if (m_auPassengerGuids[u] != ASURA_GUID_UNREGISTERED) {

            unsigned int uPassengerBPHashID = pxPassengersBP->GetParameterAsHash(0x992C9C1B + u, 0u);

            if (uPassengerBPHashID != 0u) {

                Asura_Blueprint *pxPassengerBP = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uPassengerBPHashID);
                // BUG: original tests pxPassengersBP here, not the pxPassengerBP just fetched
                if (pxPassengersBP == NULL) {

                    return;
                }

                unsigned int uMountedMarkerPointHash = pxPassengerBP->GetParameterAsHash(0x25071620, 0u);

                if (uMountedMarkerPointHash == 0u) {

                    return;
                }

                Sniper2_ServerEntity_Actor *pxPassenger = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengerGuids[u]);

                if (pxPassenger == NULL) {

                    return;
                }

                if (!m_bIsDestroyed) {

                    pxPassenger->LinkToParent(GetGuid(), uMountedMarkerPointHash, false);
                    pxPassenger->TeleportTo(GetPosition(), GetOrientation(), true);
                }
                else {

                    pxPassenger->LinkToParent(GetDestroyedVehicleContainerGuid(), uMountedMarkerPointHash, false);
                    pxPassenger->TeleportTo(GetPosition(), GetOrientation(), true);
                }
            }
        }
    }
}


// match: 0x015EEAB0
void Sniper2_ServerVehicle_Truck::TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient)
{
    Sniper2_ServerEntity_Vehicle::TakeDamageExtended(xDamage, bForceFatal, bSendMessageToClient);
}


// match: 0x015EEB20
void Sniper2_ServerVehicle_Truck::AddPassengers()
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint == NULL) {

        return;
    }

    unsigned int uPassengersBPHashID = pxBlueprint->GetParameterAsHash(0x8C67E927, 0u);

    Asura_Blueprint *pxPassengersBP = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uPassengersBPHashID);

    if (pxPassengersBP == NULL) {

        return;
    }

    for (unsigned int u = 0; u < 8; ++u) {

        if (m_auPassengerGuids[u] != ASURA_GUID_UNREGISTERED) {

            unsigned int uPassengerBPHashID = pxPassengersBP->GetParameterAsHash(0x992C9C1B + u, 0u);

            if (uPassengerBPHashID != 0u) {

                CreateAndAddPassenger(m_auPassengerGuids[u], uPassengerBPHashID, u);

                Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengerGuids[u]);

                if (pxActor != NULL) {

                    switch (u)
                    {
                    case 0: pxActor->SetIsTruckDriver(true); break;
                    case 1: pxActor->SetIsTruckFrontPassenger(true); break;
                    case 2: pxActor->SetIsTruckTrooper1(true); break;
                    case 3: pxActor->SetIsTruckTrooper2(true); break;
                    case 4: pxActor->SetIsTruckTrooper3(true); break;
                    case 5: pxActor->SetIsTruckTrooper4(true); break;
                    case 6: pxActor->SetIsTruckTrooper5(true); break;
                    case 7: pxActor->SetIsTruckTrooper6(true); break;
                    default: break;
                    }
                }
            }
        }
    }
}


// match: 0x015EF080
void Sniper2_ServerVehicle_Truck::OnEntityActivate()
{
    Sniper2_ServerEntity_Vehicle::OnEntityActivate();


    for (unsigned int u = 0; u < 8; ++u) {

        if (m_auPassengerGuids[u] != ASURA_GUID_UNREGISTERED) {

            Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengerGuids[u]);

            if (pxActor != NULL && !pxActor->IsEntityActive()) {

                Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_ACTIVATE, 0u, 0, NULL);

                if (pxMessage != NULL) {

                    pxMessage->SetToGuid(pxActor->GetGuid());
                    pxMessage->SetFromGuid(GetGuid());
                    Asura_Network::Send(pxMessage, true, true);
                }


                Asura_Message *pxPauseMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_SET_PAUSED, sizeof(Axon_Msg_Set_Paused), 0, NULL);

                if (pxPauseMessage != NULL) {

                    Axon_Msg_Set_Paused *pxData = static_cast<Axon_Msg_Set_Paused *>(pxPauseMessage->GetData());

                    if (pxData != NULL) {

                        pxData->m_bPause = true;
                        pxPauseMessage->SetToGuid(pxActor->GetGuid());
                        pxPauseMessage->SetFromGuid(GetGuid());
                        pxActor->HandleMessage(pxPauseMessage);
                    }

                    Asura_Network::DestroyMessage(pxPauseMessage);
                }
            }
        }
    }
}


// match: 0x015EF2D0
bool Sniper2_ServerVehicle_Truck::HandleMessage(const Asura_Message *pxMessage)
{
    return Sniper2_ServerEntity_Vehicle::HandleMessage(pxMessage);
}


// match: 0x015EF330
void Sniper2_ServerVehicle_Truck::Update()
{
    Sniper2_ServerEntity_Vehicle::Update();

    if (!m_bPassengersAdded) {

        Sniper2_ClientVehicle_Truck *pxClient = Sniper2_ClientVehicle_Truck::FindEntity(GetGuid());

        if (pxClient != NULL) {

            unsigned int uNumPassengers = 0u;

            for (unsigned int u = 0; u < 8; ++u) {

                if (m_auPassengerGuids[u] != ASURA_GUID_UNREGISTERED) {

                    ++uNumPassengers;
                }
            }

            unsigned int uNumClientPasengers = 0u;
            for (unsigned int u = 0; u < 8; ++u) {

                if (m_auPassengerGuids[u] != ASURA_GUID_UNREGISTERED) {

                    Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(m_auPassengerGuids[u]);

                    if (pxActor != NULL) {

                        ++uNumClientPasengers;
                    }
                }
            }

            if (uNumClientPasengers == uNumPassengers) {

                AddPassengers();
                m_bPassengersAdded = true;
            }
        }
    }

    if (GetShouldDismountPassengersOnThreat()) {

        if (GetVelocity().ApproximatelyEquals(Asura_Maths::ZeroVector3, 0.000001f)) {

            Sniper2_Brain_Vehicle *pxVehicleBrain = static_cast<Sniper2_Brain_Vehicle *>(GetBrain());

            if (pxVehicleBrain != NULL) {

                if (pxVehicleBrain->GetBestTruckKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED) {

                    if (!m_bDismountPassengersRequested) {

                        m_bDismountPassengersRequested = true;

                        bool bPassengersToDismount[8];

                        for (unsigned int u = 0; u < 8; ++u) {

                            if (m_auPassengerGuids[u] != ASURA_GUID_UNREGISTERED) {

                                bPassengersToDismount[u] = true;
                            }
                        }

                        SetDismountHasStarted(true);
                        SetPassengersToDismount(bPassengersToDismount);
                    }
                }
            }
        }
    }
}



// match: 0x015EF720
void Sniper2_ServerVehicle_Truck::DriverIsDismounting(bool bIsFastMethod)
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_OPENDOOR, sizeof(Sniper2_Message_Vehicle_OpenDoor), 0, NULL);

    if (pxMessage != NULL) {

        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetGuid());

        Sniper2_Message_Vehicle_OpenDoor *pxMsgData = static_cast<Sniper2_Message_Vehicle_OpenDoor *>(pxMessage->GetData());

        if (pxMsgData != NULL) {

            if (bIsFastMethod) {

                pxMsgData->m_uAnimHashID = GetBlueprint()->GetParameterAsHash(0xD51E173C, 0u);
            }
            else {

                pxMsgData->m_uAnimHashID = GetBlueprint()->GetParameterAsHash(0x3E15B30E, 0u);
            }

            pxMsgData->m_bDoorIsLeft = true;
            pxMsgData->m_bDoorIsBack = false;
            m_bDriverHasDismounted = true;
            Asura_Network::Send(pxMessage, true, true);

            return;
        }
        Asura_Network::DestroyMessage(pxMessage);
    }

}


// match: 0x015EF890
void Sniper2_ServerVehicle_Truck::FrontPassengerIsDismounting(bool bIsFastMethod)
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_OPENDOOR, sizeof(Sniper2_Message_Vehicle_OpenDoor), 0, NULL);

    if (pxMessage != NULL) {

        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetGuid());

        Sniper2_Message_Vehicle_OpenDoor *pxMsgData = static_cast<Sniper2_Message_Vehicle_OpenDoor *>(pxMessage->GetData());

        if (pxMsgData != NULL) {

            if (bIsFastMethod) {

                pxMsgData->m_uAnimHashID = GetBlueprint()->GetParameterAsHash(0x23C651AB, 0u);
            }
            else {

                pxMsgData->m_uAnimHashID = GetBlueprint()->GetParameterAsHash(0xF0606F3F, 0u);
            }

            pxMsgData->m_bDoorIsLeft = false;
            pxMsgData->m_bDoorIsBack = false;

            Asura_Network::Send(pxMessage, true, true);

            return;
        }
        Asura_Network::DestroyMessage(pxMessage);
    }

}


// match: 0x015EF9F0
void Sniper2_ServerVehicle_Truck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 0u;

    xStream >> uVersion;

    Sniper2_ServerEntity_Vehicle::ReadFromChunkStream(xStream);

    if (uVersion >= 1u) {

        for (unsigned int u = 0; u < 8; ++u) {

            xStream >> m_auPassengerGuids[u];
        }
    }

    if (uVersion >= 2u) {

        xStream >> m_bShouldDismountPassengersOnThreat;
    }

    if (uVersion >= 3u) {

        xStream >> m_bDriverHasDismounted;
    }
}


// match: 0x015EFB20
void Sniper2_ServerVehicle_Truck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_TRUCK_CHUNK_VERSION;

    Sniper2_ServerEntity_Vehicle::WriteToChunkStream(xStream);

    for (unsigned int u = 0; u < 8; ++u) {

        xStream << m_auPassengerGuids[u];
    }

    xStream << m_bShouldDismountPassengersOnThreat;
    xStream << m_bDriverHasDismounted;
}


// match: 0x015EFBF0
void Sniper2_ServerVehicle_Truck::RemovePassenger(unsigned int uGuid)
{
    for (unsigned int u = 0; u < 8; ++u) {

        if (m_auPassengerGuids[u] == uGuid) {

            m_auPassengerGuids[u] = ASURA_GUID_UNREGISTERED;
        }
    }
}
















// match: 0x015EFC80
unsigned int Sniper2_ServerVehicle_Truck::GetNumberOfFuelCaps() const
{
    return 2u;
}


// match: 0x015EFCC0
unsigned int Sniper2_ServerVehicle_Truck::GetCapHash(unsigned int uIndex) const
{
    Sniper2_ClientVehicle_Truck *pxClientTruck = Sniper2_ClientVehicle_Truck::FindEntity(GetGuid());

    if (pxClientTruck != NULL) {

        if (uIndex == 0u) {

            return pxClientTruck->GetAttachmentID(Sniper2_ClientVehicle_Truck::TRUCK_ATTACHMENT_FUEL_CAP_LEFT);
        }
        else {

            return pxClientTruck->GetAttachmentID(Sniper2_ClientVehicle_Truck::TRUCK_ATTACHMENT_FUEL_CAP_RIGHT);
        }
    }

    return 0u;
}


// match: 0x015EFDC0
unsigned int Sniper2_ServerVehicle_Truck::GetInitialStateForDestroyedContainer(bool bFuelCapKill, unsigned int uFuelCapIndex)
{
    if (GetBlueprint() == NULL) {

        return 0u;
    }

    if (bFuelCapKill) {

        if (uFuelCapIndex == 0u) {

            return GetBlueprint()->GetParameterAsHash(0x15FB245A, 0u);
        }
        else {

            return GetBlueprint()->GetParameterAsHash(0xA9BFC829, 0u);
        }
    }
    else {

        return GetBlueprint()->GetParameterAsHash(0x8B12535E, 0u);
    }
}
