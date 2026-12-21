#include "Entity/PhysicalObject/Vehicle/PassengerCar/Sniper2_ServerVehicle_PassengerCar.h"
#include "Entity/PhysicalObject/Vehicle/PassengerCar/Sniper2_ClientVehicle_PassengerCar.h"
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
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"












// data: 0x01E64DC8
Asura_Hashed_List<Sniper2_ServerVehicle_PassengerCar> Sniper2_ServerVehicle_PassengerCar::s_xList(2, false);






// match: 0x015F9150
// Sniper2_ServerVehicle_PassengerCar::Sniper2_ServerVehicle_PassengerCar
Sniper2_ServerVehicle_PassengerCar::Sniper2_ServerVehicle_PassengerCar(unsigned short usClassification, unsigned int uGUID)
    : Asura_Entity_Server(usClassification, uGUID), Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED), PARENT(usClassification, uGUID), m_bPassengersAdded(false), m_fMovementAngle(0.0f), m_xTargetTurnDirection(Asura_Maths::ZeroVector3)
{

    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u) {

        m_auPassengerGuids[u] = ASURA_GUID_UNREGISTERED;
    }

    s_xList.AddToList(this, true);
}

// match: 0x015F9470
// Sniper2_ServerVehicle_PassengerCar::~Sniper2_ServerVehicle_PassengerCar
Sniper2_ServerVehicle_PassengerCar::~Sniper2_ServerVehicle_PassengerCar()
{
    s_xList.RemoveFromList(this);
}

// match: 0x015F9590
// Sniper2_ServerVehicle_PassengerCar::MakeClientUpdateMessage
void Sniper2_ServerVehicle_PassengerCar::MakeClientUpdateMessage()
{
    Sniper2_Message_PassengerCar_ClientUpdate xData;

    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Sniper2_Message_PassengerCar_ClientUpdate), GetClassification(), &xData);

    if (pxMsg == NULL) {

        return;
    }

    xData.FillPassengerCar(*this);

    Send(pxMsg, 2);
}

// match: 0x015F96C0
// Sniper2_ServerVehicle_PassengerCar::Create
Asura_Entity *Sniper2_ServerVehicle_PassengerCar::Create(unsigned int uGUID)
{
    Sniper2_ServerVehicle_PassengerCar *pxCar = new Sniper2_ServerVehicle_PassengerCar(SNIPER2_ENTITYCLASS_PASSENGERCAR, uGUID);

    pxCar->CreateAndInitialiseBrain();

    return pxCar;
}

// match: 0x015F97F0
// Sniper2_ServerVehicle_PassengerCar::PostLoadInitialise
void Sniper2_ServerVehicle_PassengerCar::PostLoadInitialise()
{
    Sniper2_ServerEntity_Vehicle::PostLoadInitialise();
}

// match: 0x015F9850
// Sniper2_ServerVehicle_PassengerCar::TakeDamageExtended
void Sniper2_ServerVehicle_PassengerCar::TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient)
{
    Sniper2_ServerEntity_Vehicle::TakeDamageExtended(xDamage, bForceFatal, bSendMessageToClient);
}

// match: 0x015F98C0
// Sniper2_ServerVehicle_PassengerCar::OnEntityActivate
void Sniper2_ServerVehicle_PassengerCar::OnEntityActivate()
{
    Sniper2_ServerEntity_Vehicle::OnEntityActivate();


    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u) {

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

// match: 0x015F9B10
// Sniper2_ServerVehicle_PassengerCar::AttachPassengers
void Sniper2_ServerVehicle_PassengerCar::AttachPassengers()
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

    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u) {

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

// match: 0x015F9E90
// Sniper2_ServerVehicle_PassengerCar::DetachPassengers
void Sniper2_ServerVehicle_PassengerCar::DetachPassengers()
{
    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u) {

        Sniper2_ServerEntity_Actor *pxPassenger = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengerGuids[u]);

        if (pxPassenger != NULL && pxPassenger->GetParentGuid() != ASURA_GUID_UNREGISTERED) {

            pxPassenger->UnlinkFromParent();
        }
    }
}

// match: 0x015F9F60
// Sniper2_ServerVehicle_PassengerCar::HandleMessage
bool Sniper2_ServerVehicle_PassengerCar::HandleMessage(const Asura_Message *pxMessage)
{
    return Sniper2_ServerEntity_Vehicle::HandleMessage(pxMessage);
}

// match: 0x015F9FC0
// Sniper2_ServerVehicle_PassengerCar::Update
void Sniper2_ServerVehicle_PassengerCar::Update()
{
    Sniper2_ServerEntity_Vehicle::Update();

    if (!m_bPassengersAdded) {

        Sniper2_ClientVehicle_PassengerCar *pxClient = Sniper2_ClientVehicle_PassengerCar::FindEntity(GetGuid());

        if (pxClient != NULL) {

            unsigned int uNumPassengers = 0u;

            for (unsigned int u = 0; u < MAX_PASSENGERS; ++u) {

                if (m_auPassengerGuids[u] != ASURA_GUID_UNREGISTERED) {

                    ++uNumPassengers;
                }
            }

            unsigned int uNumClientPasengers = 0u;
            for (unsigned int u = 0; u < MAX_PASSENGERS; ++u) {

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
}

// match: 0x015FA1A0
void Sniper2_ServerVehicle_PassengerCar::PassengerIsDismounting(bool bIsFastMethod, bool bIsLeft, bool bIsBack)
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_OPENDOOR, sizeof(Sniper2_Message_Vehicle_OpenDoor), 0, NULL);

    if (pxMessage != NULL) {

        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetGuid());

        Sniper2_Message_Vehicle_OpenDoor *pxMsgData = static_cast<Sniper2_Message_Vehicle_OpenDoor *>(pxMessage->GetData());

        if (pxMsgData != NULL) {

            if (!bIsBack && bIsLeft) {

                pxMsgData->m_uAnimHashID = GetBlueprint()->GetParameterAsHash(0x3E15B30E, 0u);
            }
            else if (!bIsBack && !bIsLeft) {

                pxMsgData->m_uAnimHashID = GetBlueprint()->GetParameterAsHash(0xF0606F3F, 0u);
            }
            else if (bIsBack && bIsLeft) {

                pxMsgData->m_uAnimHashID = GetBlueprint()->GetParameterAsHash(0x4E7D3A10, 0u);
            }
            else if (bIsBack && !bIsLeft) {

                pxMsgData->m_uAnimHashID = GetBlueprint()->GetParameterAsHash(0x9D25747F, 0u);
            }

            pxMsgData->m_bDoorIsLeft = bIsLeft;
            pxMsgData->m_bDoorIsBack = bIsBack;

            Asura_Network::Send(pxMessage, true, true);

            return;
        }
        Asura_Network::DestroyMessage(pxMessage);
    }

}

// match: 0x015FA3C0
// Sniper2_ServerVehicle_PassengerCar::AddPassengers
void Sniper2_ServerVehicle_PassengerCar::AddPassengers()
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

    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u) {

        if (m_auPassengerGuids[u] != ASURA_GUID_UNREGISTERED) {

            unsigned int uPassengerBPHashID = pxPassengersBP->GetParameterAsHash(0x992C9C1B + u, 0u);

            if (uPassengerBPHashID != 0u) {

                CreateAndAddPassenger(m_auPassengerGuids[u], uPassengerBPHashID, u);

                Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(m_auPassengerGuids[u]);

                if (pxActor != NULL) {

                    switch (u)
                    {
                    case 0: pxActor->SetIsCarDriver(true); break;
                    case 1: pxActor->SetIsCarFrontPassenger(true); break;
                    case 2: pxActor->SetIsCarBackPassenger1(true); break;
                    case 3: pxActor->SetIsCarBackPassenger2(true); break;
                    default: break;
                    }
                }
            }
        }
    }
}


// match: 0x015FA770
// Sniper2_ServerVehicle_PassengerCar::ReadFromChunkStream
void Sniper2_ServerVehicle_PassengerCar::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 0u;

    xStream >> uVersion;

    Sniper2_ServerEntity_Vehicle::ReadFromChunkStream(xStream);

    if (uVersion >= CURRENT_TRUCK_CHUNK_VERSION) {

        for (unsigned int u = 0; u < MAX_PASSENGERS; ++u) {

            xStream >> m_auPassengerGuids[u];
        }
    }
}

// match: 0x015FA860
// Sniper2_ServerVehicle_PassengerCar::WriteToChunkStream
void Sniper2_ServerVehicle_PassengerCar::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_TRUCK_CHUNK_VERSION;

    Sniper2_ServerEntity_Vehicle::WriteToChunkStream(xStream);

    for (unsigned int u = 0; u < MAX_PASSENGERS; ++u) {

        xStream << m_auPassengerGuids[u];
    }
}

// match: 0x015FA900
// Sniper2_ServerVehicle_PassengerCar::RemovePassenger
void Sniper2_ServerVehicle_PassengerCar::RemovePassenger(unsigned int uGuid)
{
    // BUG: original loops over 8 entries although the array holds only MAX_PASSENGERS (4)
    for (unsigned int u = 0; u < 8; ++u) {

        if (m_auPassengerGuids[u] == uGuid) {

            m_auPassengerGuids[u] = ASURA_GUID_UNREGISTERED;
        }
    }
}
// match: 0x015FA990
// Sniper2_ServerVehicle_PassengerCar::GetInitialStateForDestroyedContainer
unsigned int Sniper2_ServerVehicle_PassengerCar::GetInitialStateForDestroyedContainer(bool bFuelCapKill, unsigned int uFuelCapIndex)
{
    if (GetBlueprint() == NULL) {

        return 0u;
    }

    return GetBlueprint()->GetParameterAsHash(0x8B12535E, 0u);
}
