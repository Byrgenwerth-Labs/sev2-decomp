#include "Entity/Triggers/Sniper2_ServerEntity_VolumeTrigger.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Physics/Asura_Physics_Object.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_HashedList.h"
#include "Network/Asura_Guid.h"
#include "Volume/Asura_VolumeGroup.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"





























// data: 0x01E64110
Asura_Hashed_List<Sniper2_ServerEntity_VolumeTrigger> Sniper2_ServerEntity_VolumeTrigger::s_xList(3, false);

// match: 0x0152B170
// Sniper2_ServerEntity_VolumeTrigger::Sniper2_ServerEntity_VolumeTrigger
Sniper2_ServerEntity_VolumeTrigger::Sniper2_ServerEntity_VolumeTrigger(unsigned int uGuid)
    : Asura_ServerEntity_VolumeTrigger(AsuraEntityClass_VolumeTrigger, uGuid), m_uTriggerTypeFlags(2u), m_uSpecificVehicleGuid(999u)
{
    Sniper2_ServerEntity_VolumeTrigger::s_xList.AddToList(this, true);
}

// match: 0x0152B280
// Sniper2_ServerEntity_VolumeTrigger::~Sniper2_ServerEntity_VolumeTrigger
Sniper2_ServerEntity_VolumeTrigger::~Sniper2_ServerEntity_VolumeTrigger()
{
    Sniper2_ServerEntity_VolumeTrigger::s_xList.RemoveFromList(this);
}

// match: 0x0152B2F0
// Sniper2_ServerEntity_VolumeTrigger::GetOccupierGuid
unsigned int Sniper2_ServerEntity_VolumeTrigger::GetOccupierGuid() const
{
    unsigned int uTriggerTypeFlagsToTest = m_uTriggerTypeFlags;
    for (int iTriggerType = 0; iTriggerType < NUM_SNIPER2_VOLUMETRIGGER_TYPES; ++iTriggerType) {
        if (uTriggerTypeFlagsToTest & (1u << iTriggerType)) {
            switch (iTriggerType) {
            case SNIPER2_VTT_SPECIFICGUID: {
                const Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(m_uSpecificGuid);
                if (pxActor != NULL) {
                    if (ContainsEntity(pxActor)) {
                        return m_uSpecificGuid;
                    }
                }
                break;
            }
            case SNIPER2_VTT_PLAYER_1:
            case SNIPER2_VTT_PLAYER_2: {
                unsigned int uTargetguid = (iTriggerType != SNIPER2_VTT_PLAYER_1) + 1000;
                const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(uTargetguid);
                if (pxPlayerInfo != NULL && pxPlayerInfo->GetPuppet() != NULL && ContainsEntity(pxPlayerInfo->GetPuppet())) {
                    return pxPlayerInfo->GetPuppetGuid();
                }
                break;
            }
            case SNIPER2_VTT_PLAYER_ALL: {
                for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true); !xIt.Done(); xIt.Next()) {
                    const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = xIt.GetCurrent();
                    if (pxPlayerInfo != NULL && pxPlayerInfo->GetPuppet() != NULL) {
                        if (!ContainsEntity(pxPlayerInfo->GetPuppet())) {
                            return 999u;
                        }
                    }
                }
                return 1000u;
            }
            case SNIPER2_VTT_PLAYER_ANY:
            case SNIPER2_VTT_PLAYER_SPOTTER:
            case SNIPER2_VTT_PLAYER_SNIPER: {
                for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true); !xIt.Done(); xIt.Next()) {
                    const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = xIt.GetCurrent();
                    if (pxPlayerInfo != NULL) {
                        bool bTest = ((iTriggerType == SNIPER2_VTT_PLAYER_SNIPER && pxPlayerInfo->GetPlayerSlot() == SNIPER2_PLAYER_SNIPER) || (iTriggerType == SNIPER2_VTT_PLAYER_SPOTTER && pxPlayerInfo->GetPlayerSlot() == SNIPER2_PLAYER_SPOTTER) || iTriggerType == SNIPER2_VTT_PLAYER_ANY);
                        if (bTest && pxPlayerInfo->GetPuppet() != NULL) {
                            if (ContainsEntity(pxPlayerInfo->GetPuppet())) {
                                return pxPlayerInfo->GetPuppetGuid();
                            }
                        }
                    }
                }
                break;
            }
            case SNIPER2_VTT_ACTOR: {
                Asura_Bounding_Box xVolumeGroupAABB;
                GetVolumeGroup()->GetEncompassingAABB(xVolumeGroupAABB);
                Sniper2_ActorBVH_Test_Callback xActorCallback(this);
                Sniper2_ServerEntity_Actor::GetBVH().TestAABB<Sniper2_ActorBVH_Test_Callback>(xVolumeGroupAABB, xActorCallback);
                if (xActorCallback.GetResultGuid() != 999u) {
                    return xActorCallback.GetResultGuid();
                }
                break;
            }
            case SNIPER2_VTT_SPECIFIC_VEHICLE: {
                const Sniper2_ServerEntity_Vehicle *pxVehicle = Sniper2_ServerEntity_Vehicle::FindEntity(m_uSpecificVehicleGuid);
                if (pxVehicle != NULL) {
                    if (ContainsEntity(pxVehicle)) {
                        return m_uSpecificVehicleGuid;
                    }
                }
                break;
            }
            case SNIPER2_VTT_AI_ACTOR_ANY: {
                Asura_Bounding_Box xVolumeGroupAABB;
                GetVolumeGroup()->GetEncompassingAABB(xVolumeGroupAABB);
                Sniper2_EntityActorBVH_AABB_List_Callback<Sniper2_ServerEntity_Actor> xActorCallback(xVolumeGroupAABB, 999u);
                Sniper2_ServerEntity_Actor::GetBVH().TestAABB<Sniper2_EntityActorBVH_AABB_List_Callback<Sniper2_ServerEntity_Actor> >(xVolumeGroupAABB, xActorCallback);
                if (xActorCallback.GetResults().GetNumEntries()) {
                    Asura_List_It<Sniper2_ServerEntity_Actor> xIt(&xActorCallback.GetResults());
                    while (!xIt.Done()) {
                        Sniper2_ServerEntity_Actor *pxActor = xIt.GetCurrent();
                        if (pxActor != NULL && !pxActor->IsPlayer()) {










                            if (ContainsEntity(pxActor)) {
                                return pxActor->GetGuid();
                            }
                        }
                        xIt.Next();
                    }
                }
                break;
            }












































            default: {
                ASURA_ASSERT(false, "Unknown triggering type for volume trigger");
                break;
            }
            }
        }
    }

    return 999u;
}

// match: 0x0152BB30
// Sniper2_ServerEntity_VolumeTrigger::GetNumOccupiers
int Sniper2_ServerEntity_VolumeTrigger::GetNumOccupiers() const
{
    int iNumOccupiers = 0;
    for (int iTriggerType = 0; iTriggerType < NUM_SNIPER2_VOLUMETRIGGER_TYPES; ++iTriggerType) {
        if (m_uTriggerTypeFlags & (1u << iTriggerType)) {
            switch (iTriggerType) {
            case SNIPER2_VTT_SPECIFICGUID: {
                const Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(m_uSpecificGuid);
                if (pxActor != NULL) {
                    if (ContainsEntity(pxActor)) {
                        ++iNumOccupiers;
                    }
                }
                break;
            }
            case SNIPER2_VTT_PLAYER_ALL: {
                bool bAllTrigger = true;
                for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true); !xIt.Done(); xIt.Next()) {
                    const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = xIt.GetCurrent();
                    if (pxPlayerInfo != NULL && pxPlayerInfo->GetPuppet() != NULL) {
                        if (!ContainsEntity(pxPlayerInfo->GetPuppet())) {
                            bAllTrigger = false;
                        }
                    }
                }
                if (bAllTrigger && Sniper2_ServerEntity_PlayerInfo::GetList() != NULL) {
                    iNumOccupiers = Sniper2_ServerEntity_PlayerInfo::GetList()->GetNumEntries() + iNumOccupiers;
                }
                break;
            }
            case SNIPER2_VTT_PLAYER_1:
            case SNIPER2_VTT_PLAYER_2: {
                unsigned int uTargetguid = (iTriggerType != SNIPER2_VTT_PLAYER_1) + 1000;
                const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(uTargetguid);
                if (pxPlayerInfo != NULL && pxPlayerInfo->GetPuppet() != NULL && ContainsEntity(pxPlayerInfo->GetPuppet())) {
                    ++iNumOccupiers;
                }
                break;
            }
            case SNIPER2_VTT_PLAYER_ANY:
            case SNIPER2_VTT_PLAYER_SPOTTER:
            case SNIPER2_VTT_PLAYER_SNIPER: {
                for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true); !xIt.Done(); xIt.Next()) {
                    const Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = xIt.GetCurrent();
                    if (pxPlayerInfo != NULL) {
                        bool bTest = ((iTriggerType == SNIPER2_VTT_PLAYER_SNIPER && pxPlayerInfo->GetPlayerSlot() == SNIPER2_PLAYER_SNIPER) || (iTriggerType == SNIPER2_VTT_PLAYER_SPOTTER && pxPlayerInfo->GetPlayerSlot() == SNIPER2_PLAYER_SPOTTER) || iTriggerType == SNIPER2_VTT_PLAYER_ANY);
                        if (bTest && pxPlayerInfo->GetPuppet() != NULL) {
                            if (ContainsEntity(pxPlayerInfo->GetPuppet())) {
                                ++iNumOccupiers;
                            }
                        }
                    }
                }
                break;
            }
            case SNIPER2_VTT_ACTOR: {
                Asura_Bounding_Box xVolumeGroupAABB;
                GetVolumeGroup()->GetEncompassingAABB(xVolumeGroupAABB);
                Sniper2_EntityActorBVH_AABB_List_Callback<Sniper2_ServerEntity_Actor> xActorCallback(xVolumeGroupAABB, 999u);
                Sniper2_ServerEntity_Actor::GetBVH().TestAABB<Sniper2_EntityActorBVH_AABB_List_Callback<Sniper2_ServerEntity_Actor> >(xVolumeGroupAABB, xActorCallback);
                if (xActorCallback.GetResults().GetNumEntries()) {
                    Asura_List_It<Sniper2_ServerEntity_Actor> xIt(&xActorCallback.GetResults());
                    while (!xIt.Done()) {
                        if (ContainsEntity(xIt.GetCurrent())) {
                            ++iNumOccupiers;
                        }
                        xIt.Next();
                    }
                }
                break;
            }
            case SNIPER2_VTT_SPECIFIC_VEHICLE: {
                const Sniper2_ServerEntity_Vehicle *pxVehicle = Sniper2_ServerEntity_Vehicle::FindEntity(m_uSpecificVehicleGuid);
                if (pxVehicle != NULL) {
                    if (ContainsEntity(pxVehicle)) {
                        ++iNumOccupiers;
                    }
                }
                break;
            }
            case SNIPER2_VTT_AI_ACTOR_ANY: {
                Asura_Bounding_Box xVolumeGroupAABB;
                GetVolumeGroup()->GetEncompassingAABB(xVolumeGroupAABB);
                Sniper2_EntityActorBVH_AABB_List_Callback<Sniper2_ServerEntity_Actor> xActorCallback(xVolumeGroupAABB, 999u);
                Sniper2_ServerEntity_Actor::GetBVH().TestAABB<Sniper2_EntityActorBVH_AABB_List_Callback<Sniper2_ServerEntity_Actor> >(xVolumeGroupAABB, xActorCallback);
                if (xActorCallback.GetResults().GetNumEntries()) {
                    Asura_List_It<Sniper2_ServerEntity_Actor> xIt(&xActorCallback.GetResults());
                    while (!xIt.Done()) {
                        Sniper2_ServerEntity_Actor *pxActor = xIt.GetCurrent();
                        if (pxActor != NULL && !pxActor->IsPlayer()) {












                            if (ContainsEntity(pxActor)) {
                                ++iNumOccupiers;
                            }
                        }
                        xIt.Next();
                    }
                }
                break;
            }














































            default: {
                ASURA_ASSERT(false, "Unknown triggering type for volume trigger");
                break;
            }
            }
        }
    }

    return iNumOccupiers;
}

// match: 0x0152C2C0
// Sniper2_ServerEntity_VolumeTrigger::WriteToClientCreateStream
void Sniper2_ServerEntity_VolumeTrigger::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    Asura_ServerEntity_VolumeTrigger::WriteToClientCreateStream(xStream);

    xStream << m_uTriggerTypeFlags;
}

// match: 0x0152C330
void Sniper2_ServerEntity_VolumeTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const int iVersion = 1;
    xStream << iVersion;

    Asura_ServerEntity_VolumeTrigger::WriteToChunkStream(xStream);

    xStream << m_uTriggerTypeFlags;
    xStream << m_uSpecificVehicleGuid;
}

// match: 0x0152C3D0
// Sniper2_ServerEntity_VolumeTrigger::ReadFromChunkStream
void Sniper2_ServerEntity_VolumeTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    ASURA_ASSERT(iVersion <= iSNIPER2_VOLUME_TRIGGER_CHUNK_VERSION, "Unexpected version for Sniper2 volume trigger");

    Asura_ServerEntity_VolumeTrigger::ReadFromChunkStream(xStream);

    if (iVersion == 0) {

        xStream >> m_uTriggerTypeFlags;
    }


    if (iVersion == 1) {

        xStream >> m_uTriggerTypeFlags;
        xStream >> m_uSpecificVehicleGuid;
    }
}
// match: 0x0152C520
void Sniper2_ServerEntity_VolumeTrigger::PostLoadInitialise()
{
    Asura_Entity_Server::PostLoadInitialise();

    if (m_uTriggerTypeFlags & (1u << SNIPER2_VTT_TRIP_MINE_PART)) {

        m_uFlags |= 8;
    }
}

// match: 0x0152C5A0
// Sniper2_ServerEntity_VolumeTrigger::ContainsEntity
bool Sniper2_ServerEntity_VolumeTrigger::ContainsEntity(const Sniper2_ServerEntity_PhysicalObject *pxPhysical) const
{
    Asura_Physics_Object *pxPhys;

    if (pxPhysical == NULL || !pxPhysical->IsEntityActive() || (!pxPhysical->IsPlayer() && pxPhysical->IsDead())) {

        return false;
    }

    pxPhys = NULL;
    pxPhys = pxPhysical->GetPhysicsObject();
    if (pxPhys == NULL) {

        Sniper2_ClientEntity_PhysicalObject *pxClient = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxPhysical->GetGuid(), true);
        if (pxClient != NULL) {

            pxPhys = pxClient->GetPhysicsObject();
        }
    }

    if (pxPhys != NULL && pxPhys->GetCollisionObject() != NULL) {

        Asura_OBB xActorOBB(pxPhys->GetCollisionObject()->GetBoundingBox(), Asura_AVector3(pxPhysical->GetPosition()), Asura_AMatrix3x3(pxPhysical->GetOrientation()));
        Asura_Bounding_Box xAABB;
        xActorOBB.CalculateEnclosingAABB(xAABB);
        return GetVolumeGroup()->Overlaps(xAABB);
    }

    else {



        ASURA_ASSERTF(false, "Could not get a collision object from the physics object from server or client\nPosition test will be used as a fallback\nObject GUID %u, Classification %u", pxPhysical->GetGuid(), pxPhysical->GetClassification());
        return Contains(pxPhysical->GetPosition());
    }
}

// match: 0x0152CAB0
// Sniper2_ActorBVH_Test_Callback::Sniper2_ActorBVH_Test_Callback
Sniper2_ActorBVH_Test_Callback::Sniper2_ActorBVH_Test_Callback(const Sniper2_ServerEntity_VolumeTrigger *pxTrigger)
    : m_pxOriginatingTrigger(pxTrigger), m_uResultGuid(999u)
{ }
// match: 0x0152CB10
void Sniper2_ActorBVH_Test_Callback::operator()(const Sniper2_ServerEntity_Actor &xActor)
{
    if (m_pxOriginatingTrigger != NULL && m_pxOriginatingTrigger->ContainsEntity(&xActor)) {

        m_uResultGuid = xActor.GetGuid();
    }
}
