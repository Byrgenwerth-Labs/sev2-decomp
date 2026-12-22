#include "Knowledge/Sniper2_Knowledge_System_Vehicle.h"

#include "Animation/Asura_Animation.h"
#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Locations/ShootAt/Sniper2_ServerEntity_ShootAt.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/SNIPER2_ENTITY_EVENT.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Touch.h"
#include "Knowledge/Sniper2_Knowledge.h"













// match: 0x014C38C0
// Sniper2_Knowledge_System_Vehicle::Sniper2_Knowledge_System_Vehicle
Sniper2_Knowledge_System_Vehicle::Sniper2_Knowledge_System_Vehicle(Sniper2_Brain_Vehicle &xBrain)
    : Sniper2_Knowledge_System(xBrain)
    , m_xBrain(xBrain)
    , m_pxOwnerVehicle(xBrain.GetOwnerVehicle())
    , m_pxBestMGThreatKnowledge(NULL)
    , m_pxBestTurretThreatKnowledge(NULL)
    , m_pxBestTruckThreatKnowledge(NULL)
    , m_pxTurretShootAtKnowledge(NULL)
    , m_pxMGBodyShootAtKnowledge(NULL)
    , m_bTargetChanged(false)
    , m_uLastTargetGuid(999u)
    , m_bSentEventOnThreat(false)
    , m_bTweenStoreExists(false)
{
}


// match: 0x014C3AE0
// Sniper2_Knowledge_System_Vehicle::~Sniper2_Knowledge_System_Vehicle
Sniper2_Knowledge_System_Vehicle::~Sniper2_Knowledge_System_Vehicle()
{
}


// match: 0x014C3B40
// Sniper2_Knowledge_System_Vehicle::InitialiseFromBlueprint
void Sniper2_Knowledge_System_Vehicle::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    Sniper2_Knowledge_System::InitialiseFromBlueprint(xBlueprint);
}

// match: 0x014C3BA0
// Sniper2_Knowledge_System_Vehicle::ReadFromChunkStream
void Sniper2_Knowledge_System_Vehicle::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 0u;
    xStream >> uVersion;

    Sniper2_Knowledge_System::ReadFromChunkStream(xStream);

    if (uVersion == CURRENT_CHUNK_VERSION) {
        xStream >> m_bTargetChanged;
        xStream >> m_uLastTargetGuid;
        xStream >> m_bSentEventOnThreat;
    }
}



// match: 0x014C3C90
// Sniper2_Knowledge_System_Vehicle::WriteToChunkStream
void Sniper2_Knowledge_System_Vehicle::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_CHUNK_VERSION;

    Sniper2_Knowledge_System::WriteToChunkStream(xStream);

    xStream << m_bTargetChanged;
    xStream << m_uLastTargetGuid;
    xStream << m_bSentEventOnThreat;
}

// match: 0x014C3D30
// Sniper2_Knowledge_System_Vehicle::Initialise
void Sniper2_Knowledge_System_Vehicle::Initialise()
{
    Sniper2_Knowledge_System::Initialise();

    switch (GetOwnerVehicle()->GetClassification()) {
    case SNIPER2_ENTITYCLASS_TANK:
    case SNIPER2_ENTITYCLASS_ARMOUREDCAR:
        m_pxBestMGThreatKnowledge = CreateKnowledge();
        m_pxBestTurretThreatKnowledge = CreateKnowledge();
        break;
    case SNIPER2_ENTITYCLASS_TRUCK:
    case SNIPER2_ENTITYCLASS_PASSENGERCAR:
        m_pxBestTruckThreatKnowledge = CreateKnowledge();
        break;
    default:
        break;
    }
}










// match: 0x014C3E90
// Sniper2_Knowledge_System_Vehicle::Update
void Sniper2_Knowledge_System_Vehicle::Update(const float fTimeslice)
{
    Sniper2_Knowledge_System::Update(fTimeslice);

    switch (GetOwnerVehicle()->GetClassification()) {
    case SNIPER2_ENTITYCLASS_TANK:
    case SNIPER2_ENTITYCLASS_ARMOUREDCAR:
        m_uLastTargetGuid = m_pxBestTurretThreatKnowledge->GetGuid();
        m_pxBestMGThreatKnowledge->Reset();
        m_pxBestTurretThreatKnowledge->Reset();
        if (GetBrain().GetTurretShootAtGuid() != 999u || GetBrain().GetMGBodyShootAtGuid() != 999u) {
            UpdateShootAtKnowledge();
        } else {
            UpdateBestTankKnowledge();
        }
        break;
    case SNIPER2_ENTITYCLASS_TRUCK:
    case SNIPER2_ENTITYCLASS_PASSENGERCAR:
        m_pxBestTruckThreatKnowledge->Reset();
        UpdateBestTruckKnowledge();
        break;
    default:
        break;
    }
}












// match: 0x014C41D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_Knowledge_System_Vehicle::UpdateShootAtKnowledge
void Sniper2_Knowledge_System_Vehicle::UpdateShootAtKnowledge()
{
    if (m_pxTurretShootAtKnowledge == NULL) {
        m_pxTurretShootAtKnowledge = CreateKnowledge();
        m_pxTurretShootAtKnowledge->m_uKnowledgeID = GetNewKnowledgeID();
    }

    if (m_pxMGBodyShootAtKnowledge == NULL) {
        m_pxMGBodyShootAtKnowledge = CreateKnowledge();
        m_pxMGBodyShootAtKnowledge->m_uKnowledgeID = GetNewKnowledgeID();
    }

    if (m_pxTurretShootAtKnowledge != NULL) {
        Sniper2_ServerEntity_Vehicle *pxOurVehicle = GetBrain().GetOwnerVehicle();
        Sniper2_ServerEntity_ShootAt *pxShootAt = Sniper2_ServerEntity_ShootAt::FindEntity(GetBrain().GetTurretShootAtGuid());

        if (pxShootAt != NULL && pxOurVehicle != NULL) {
            if (pxShootAt->GetShouldShootAtLinkedEntity()) {
                Sniper2_ServerEntity_PhysicalObject *pxPhysicalObject = Sniper2_ServerEntity_PhysicalObject::FindEntity(pxShootAt->GetShootAtEntityGuid());
                if (pxPhysicalObject != NULL) {
                    m_pxTurretShootAtKnowledge->m_uSourceGuid = pxPhysicalObject->GetGuid();
                    m_pxTurretShootAtKnowledge->m_uSourceClassification = pxPhysicalObject->GetClassification();
                    m_pxTurretShootAtKnowledge->m_iSenseID = 0;
                    m_pxTurretShootAtKnowledge->m_uTypeInformation = 1u;
                    m_pxTurretShootAtKnowledge->m_fAge = 0.0f;
                    m_pxTurretShootAtKnowledge->m_xPosition = pxPhysicalObject->GetPosition();
                    m_pxTurretShootAtKnowledge->m_xDirection = m_pxTurretShootAtKnowledge->m_xPosition - pxOurVehicle->GetPosition();
                    m_pxTurretShootAtKnowledge->m_fDistance = m_pxTurretShootAtKnowledge->m_xDirection.Normalise();
                    m_pxTurretShootAtKnowledge->m_uStateInformation = 0u;
                    m_pxTurretShootAtKnowledge->m_fTimer = 0.0f;

                    Sniper2_Sense_Vision_Vehicle *pxVehicleVision = static_cast<Sniper2_Sense_Vision_Vehicle *>(m_pxVision);
                    if (pxVehicleVision != NULL) {
                        if (pxVehicleVision->ShouldCullOnLOS(pxPhysicalObject)) {
                            m_pxTurretShootAtKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
                        } else {
                            m_pxTurretShootAtKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
                        }
                    }

                    if (pxPhysicalObject->GetClassification() == SNIPER2_ENTITYCLASS_ACTOR) {
                        Sniper2_ServerEntity_Actor *pxActor = static_cast<Sniper2_ServerEntity_Actor *>(pxPhysicalObject);
                        if (pxActor != NULL) {
                            pxActor->GetChestPosition(m_pxTurretShootAtKnowledge->m_xPosition, false);
                        }
                    }
                }
            } else if (pxShootAt->GetShootAtPlayer()) {
                unsigned int uNumPlayers = Sniper2_ServerEntity_PlayerInfo::GetList()->GetNumEntries();
                Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = NULL;
                if (uNumPlayers == 1u) {
                    pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(1000u);
                } else {
                    float fBestDist = LargeFloat;
                    unsigned int uBestGuid = 999u;
                    for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true); !xIt.Done(); xIt.Next()) {
                        const Sniper2_ServerEntity_PlayerInfo *pxCurrentPI = xIt.GetCurrent();
                        if (pxCurrentPI != NULL) {
                            const Sniper2_ServerEntity_Actor *pxCPIActor = pxCurrentPI->GetPuppet();
                            if (pxCPIActor != NULL) {
                                float fDist = (pxCPIActor->GetPosition() - pxOurVehicle->GetPosition()).MagnitudeSquared();
                                if (fBestDist > fDist) {
                                    fBestDist = fDist;
                                    uBestGuid = pxCurrentPI->GetGuid();
                                }
                            }
                        }
                    }
                    pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(uBestGuid);
                }
                if (pxPlayerInfo != NULL) {
                    Sniper2_ServerEntity_Actor *pxPlayerActor = pxPlayerInfo->GetPuppet();
                    if (pxPlayerActor != NULL) {
                        m_pxTurretShootAtKnowledge->m_uSourceGuid = pxPlayerActor->GetGuid();
                        m_pxTurretShootAtKnowledge->m_uSourceClassification = pxPlayerActor->GetClassification();
                        m_pxTurretShootAtKnowledge->m_iSenseID = 0;
                        m_pxTurretShootAtKnowledge->m_uTypeInformation = 1u;
                        m_pxTurretShootAtKnowledge->m_fAge = 0.0f;
                        m_pxTurretShootAtKnowledge->m_xPosition = pxPlayerActor->GetPosition();
                        pxPlayerActor->GetChestPosition(m_pxTurretShootAtKnowledge->m_xPosition, false);
                        m_pxTurretShootAtKnowledge->m_xDirection = m_pxTurretShootAtKnowledge->m_xPosition - pxOurVehicle->GetPosition();
                        m_pxTurretShootAtKnowledge->m_fDistance = m_pxTurretShootAtKnowledge->m_xDirection.Normalise();
                        m_pxTurretShootAtKnowledge->m_uStateInformation = 0u;
                        m_pxTurretShootAtKnowledge->m_fTimer = 0.0f;

                        Sniper2_Sense_Vision_Vehicle *pxVehicleVision = static_cast<Sniper2_Sense_Vision_Vehicle *>(m_pxVision);
                        if (pxVehicleVision != NULL) {
                            if (pxVehicleVision->ShouldCullOnLOS(pxPlayerActor)) {
                                m_pxTurretShootAtKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
                            } else {
                                m_pxTurretShootAtKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
                            }
                        }
                    }
                }
            } else {
                m_pxTurretShootAtKnowledge->m_uSourceGuid = pxShootAt->GetGuid();
                m_pxTurretShootAtKnowledge->m_uSourceClassification = pxShootAt->GetClassification();
                m_pxTurretShootAtKnowledge->m_iSenseID = 0;
                m_pxTurretShootAtKnowledge->m_uTypeInformation = 1u;
                m_pxTurretShootAtKnowledge->m_fAge = 0.0f;
                m_pxTurretShootAtKnowledge->m_xPosition = pxShootAt->GetPosition();
                m_pxTurretShootAtKnowledge->m_xDirection = m_pxTurretShootAtKnowledge->m_xPosition - pxOurVehicle->GetPosition();
                m_pxTurretShootAtKnowledge->m_fDistance = m_pxTurretShootAtKnowledge->m_xDirection.Normalise();
                m_pxTurretShootAtKnowledge->m_uStateInformation = 0u;
                m_pxTurretShootAtKnowledge->m_fTimer = 0.0f;
            }
        }

        if (m_pxBestTurretThreatKnowledge != NULL && m_pxBestTurretThreatKnowledge != m_pxTurretShootAtKnowledge) {
            DestroyKnowledge(m_pxBestTurretThreatKnowledge);
        }
        m_pxBestTurretThreatKnowledge = m_pxTurretShootAtKnowledge;

        if (m_pxBestTurretThreatKnowledge->GetGuid() != m_uLastTargetGuid && m_pxBestTurretThreatKnowledge->GetGuid() != 999u) {
            m_bTargetChanged = true;
        } else if (GetBrain().GetTurretShootAtGuid() == 999u) {
            UpdateBestTurretKnowledgeOnly();
        }
    }

    if (m_pxMGBodyShootAtKnowledge != NULL) {
        Sniper2_ServerEntity_Vehicle *pxOurVehicle = GetBrain().GetOwnerVehicle();
        Sniper2_ServerEntity_ShootAt *pxShootAt = Sniper2_ServerEntity_ShootAt::FindEntity(GetBrain().GetMGBodyShootAtGuid());

        if (pxShootAt != NULL && pxOurVehicle != NULL) {
            if (pxShootAt->GetShouldShootAtLinkedEntity()) {
                Sniper2_ServerEntity_PhysicalObject *pxPhysicalObject = Sniper2_ServerEntity_PhysicalObject::FindEntity(pxShootAt->GetShootAtEntityGuid());
                if (pxPhysicalObject != NULL) {
                    m_pxMGBodyShootAtKnowledge->m_uSourceGuid = pxPhysicalObject->GetGuid();
                    m_pxMGBodyShootAtKnowledge->m_uSourceClassification = pxPhysicalObject->GetClassification();
                    m_pxMGBodyShootAtKnowledge->m_iSenseID = 0;
                    m_pxMGBodyShootAtKnowledge->m_uTypeInformation = 1u;
                    m_pxMGBodyShootAtKnowledge->m_fAge = 0.0f;
                    m_pxMGBodyShootAtKnowledge->m_xPosition = pxPhysicalObject->GetPosition();
                    m_pxMGBodyShootAtKnowledge->m_xDirection = m_pxMGBodyShootAtKnowledge->m_xPosition - pxOurVehicle->GetPosition();
                    m_pxMGBodyShootAtKnowledge->m_fDistance = m_pxMGBodyShootAtKnowledge->m_xDirection.Normalise();
                    m_pxMGBodyShootAtKnowledge->m_uStateInformation = 0u;
                    m_pxMGBodyShootAtKnowledge->m_fTimer = 0.0f;

                    Sniper2_Sense_Vision_Vehicle *pxVehicleVision = static_cast<Sniper2_Sense_Vision_Vehicle *>(m_pxVision);
                    if (pxVehicleVision != NULL) {
                        if (pxVehicleVision->ShouldCullOnLOS(pxPhysicalObject)) {
                            m_pxMGBodyShootAtKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
                        } else {
                            m_pxMGBodyShootAtKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
                        }
                    }

                    if (pxPhysicalObject->GetClassification() == SNIPER2_ENTITYCLASS_ACTOR) {
                        Sniper2_ServerEntity_Actor *pxActor = static_cast<Sniper2_ServerEntity_Actor *>(pxPhysicalObject);
                        if (pxActor != NULL) {
                            pxActor->GetChestPosition(m_pxTurretShootAtKnowledge->m_xPosition, false);
                        }
                    }
                }
            } else if (pxShootAt->GetShootAtPlayer()) {
                unsigned int uNumPlayers = Sniper2_ServerEntity_PlayerInfo::GetList()->GetNumEntries();
                Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = NULL;
                if (uNumPlayers == 1u) {
                    pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(1000u);
                } else {
                    float fBestDist = LargeFloat;
                    unsigned int uBestGuid = 999u;
                    for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_PlayerInfo> xIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true); !xIt.Done(); xIt.Next()) {
                        const Sniper2_ServerEntity_PlayerInfo *pxCurrentPI = xIt.GetCurrent();
                        if (pxCurrentPI != NULL) {
                            const Sniper2_ServerEntity_Actor *pxCPIActor = pxCurrentPI->GetPuppet();
                            if (pxCPIActor != NULL) {
                                float fDist = (pxCPIActor->GetPosition() - pxOurVehicle->GetPosition()).MagnitudeSquared();
                                if (fBestDist > fDist) {
                                    fBestDist = fDist;
                                    uBestGuid = pxCurrentPI->GetGuid();
                                }
                            }
                        }
                    }
                    pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(uBestGuid);
                }
                if (pxPlayerInfo != NULL) {
                    Sniper2_ServerEntity_Actor *pxPlayerActor = pxPlayerInfo->GetPuppet();
                    if (pxPlayerActor != NULL) {
                        m_pxMGBodyShootAtKnowledge->m_uSourceGuid = pxPlayerActor->GetGuid();
                        m_pxMGBodyShootAtKnowledge->m_uSourceClassification = pxPlayerActor->GetClassification();
                        m_pxMGBodyShootAtKnowledge->m_iSenseID = 0;
                        m_pxMGBodyShootAtKnowledge->m_uTypeInformation = 1u;
                        m_pxMGBodyShootAtKnowledge->m_fAge = 0.0f;
                        pxPlayerActor->GetChestPosition(m_pxMGBodyShootAtKnowledge->m_xPosition, false);
                        m_pxMGBodyShootAtKnowledge->m_xDirection = m_pxMGBodyShootAtKnowledge->m_xPosition - pxOurVehicle->GetPosition();
                        m_pxMGBodyShootAtKnowledge->m_fDistance = m_pxMGBodyShootAtKnowledge->m_xDirection.Normalise();
                        m_pxMGBodyShootAtKnowledge->m_uStateInformation = 0u;
                        m_pxMGBodyShootAtKnowledge->m_fTimer = 0.0f;

                        Sniper2_Sense_Vision_Vehicle *pxVehicleVision = static_cast<Sniper2_Sense_Vision_Vehicle *>(m_pxVision);
                        if (pxVehicleVision != NULL) {
                            if (pxVehicleVision->ShouldCullOnLOS(pxPlayerActor)) {
                                m_pxMGBodyShootAtKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_HISTORICAL;
                            } else {
                                m_pxMGBodyShootAtKnowledge->m_uStateInformation = Sniper2_Knowledge::STATE_INFO_CURRENT;
                            }
                        }
                    }
                }
            } else {
                m_pxMGBodyShootAtKnowledge->m_uSourceGuid = pxShootAt->GetGuid();
                m_pxMGBodyShootAtKnowledge->m_uSourceClassification = pxShootAt->GetClassification();
                m_pxMGBodyShootAtKnowledge->m_iSenseID = 0;
                m_pxMGBodyShootAtKnowledge->m_uTypeInformation = 1u;
                m_pxMGBodyShootAtKnowledge->m_fAge = 0.0f;
                m_pxMGBodyShootAtKnowledge->m_xPosition = pxShootAt->GetPosition();
                m_pxMGBodyShootAtKnowledge->m_xDirection = m_pxMGBodyShootAtKnowledge->m_xPosition - pxOurVehicle->GetPosition();
                m_pxMGBodyShootAtKnowledge->m_fDistance = m_pxMGBodyShootAtKnowledge->m_xDirection.Normalise();
                m_pxMGBodyShootAtKnowledge->m_uStateInformation = 0u;
                m_pxMGBodyShootAtKnowledge->m_fTimer = 0.0f;
            }
        }

        if (m_pxBestMGThreatKnowledge != NULL && m_pxBestMGThreatKnowledge != m_pxMGBodyShootAtKnowledge) {
            DestroyKnowledge(m_pxBestMGThreatKnowledge);
        }
        m_pxBestMGThreatKnowledge = m_pxMGBodyShootAtKnowledge;

        if (GetBrain().GetMGBodyShootAtGuid() == 999u) {
            UpdateBestMGKnowledgeOnly();
        }
    }
}





























































































// match: 0x014C55A0
// Sniper2_Knowledge_System_Vehicle::UpdateBestMGKnowledgeOnly
void Sniper2_Knowledge_System_Vehicle::UpdateBestMGKnowledgeOnly()
{
    float fClosestMGVisionThreatDistSq = LargeFloat;
    const Asura_Vector_3 &xOurPosition = GetBrain().GetOwnerVehicle()->GetPosition();

    for (Asura_Hashed_List_It<Sniper2_Knowledge> xVisionIt(m_pxVision->GetList(), true); !xVisionIt.Done(); xVisionIt.Next()) {
        Sniper2_Knowledge *pxKnowledge = xVisionIt.GetCurrent();
        if (pxKnowledge != NULL) {
            if (pxKnowledge->m_uStateInformation != Sniper2_Knowledge::STATE_INFO_CURRENT && pxKnowledge->m_uSourceClassification == SNIPER2_ENTITYCLASS_ACTOR) {
                continue;
            }
            if (ShouldIgnoreKnowledge(pxKnowledge)) {
                continue;
            }
            if (IsPriorityTarget(pxKnowledge->GetGuid())) {
                *m_pxBestMGThreatKnowledge = *pxKnowledge;
                break;
            }
            if (pxKnowledge->m_uSourceClassification == SNIPER2_ENTITYCLASS_ACTOR) {
                const float fDistanceSq = (pxKnowledge->m_xPosition - xOurPosition).MagnitudeSquared();
                if (fClosestMGVisionThreatDistSq > fDistanceSq) {
                    fClosestMGVisionThreatDistSq = fDistanceSq;
                    *m_pxBestMGThreatKnowledge = *pxKnowledge;
                }
            }
        }
    }
}
















// match: 0x014C57E0
// Sniper2_Knowledge_System_Vehicle::UpdateBestTurretKnowledgeOnly
void Sniper2_Knowledge_System_Vehicle::UpdateBestTurretKnowledgeOnly()
{
    float fClosestVisionThreatDistSq = LargeFloat;
    const Asura_Vector_3 &xOurPosition = GetBrain().GetOwnerVehicle()->GetPosition();

    for (Asura_Hashed_List_It<Sniper2_Knowledge> xVisionIt(m_pxVision->GetList(), true); !xVisionIt.Done(); xVisionIt.Next()) {
        Sniper2_Knowledge *pxKnowledge = xVisionIt.GetCurrent();
        if (pxKnowledge != NULL) {
            if (pxKnowledge->m_uStateInformation != Sniper2_Knowledge::STATE_INFO_CURRENT && pxKnowledge->m_uStateInformation != Sniper2_Knowledge::STATE_INFO_HISTORICAL && pxKnowledge->m_uSourceClassification == SNIPER2_ENTITYCLASS_ACTOR) {
                continue;
            }
            if (ShouldIgnoreKnowledge(pxKnowledge)) {
                continue;
            }
            if (IsPriorityTarget(pxKnowledge->GetGuid())) {
                *m_pxBestMGThreatKnowledge = *pxKnowledge;
                break;
            }
            const float fDistanceSq = (pxKnowledge->m_xPosition - xOurPosition).MagnitudeSquared();
            if (fClosestVisionThreatDistSq > fDistanceSq) {
                fClosestVisionThreatDistSq = fDistanceSq;
                *m_pxBestTurretThreatKnowledge = *pxKnowledge;
            }
        }
    }
}

















// match: 0x014C5A10
// Sniper2_Knowledge_System_Vehicle::UpdateBestTankKnowledge
void Sniper2_Knowledge_System_Vehicle::UpdateBestTankKnowledge()
{
    float fClosestMGVisionThreatDistSq = LargeFloat;
    float fClosestTurretVisionThreatDistSq = LargeFloat;
    const Asura_Vector_3 &xOurPosition = GetBrain().GetOwnerVehicle()->GetPosition();

    for (Asura_Hashed_List_It<Sniper2_Knowledge> xVisionIt(m_pxVision->GetList(), true); !xVisionIt.Done(); xVisionIt.Next()) {
        Sniper2_Knowledge *pxKnowledge = xVisionIt.GetCurrent();
        if (pxKnowledge != NULL) {
            if (pxKnowledge->m_uStateInformation != Sniper2_Knowledge::STATE_INFO_CURRENT && pxKnowledge->m_uStateInformation != Sniper2_Knowledge::STATE_INFO_HISTORICAL && pxKnowledge->m_uSourceClassification == SNIPER2_ENTITYCLASS_ACTOR) {
                continue;
            }
            if (ShouldIgnoreKnowledge(pxKnowledge)) {
                continue;
            }
            if (IsPriorityTarget(pxKnowledge->GetGuid())) {
                *m_pxBestMGThreatKnowledge = *pxKnowledge;
                *m_pxBestTurretThreatKnowledge = *pxKnowledge;
                break;
            }
            if (pxKnowledge->m_uSourceClassification == SNIPER2_ENTITYCLASS_ACTOR) {
                const float fDistanceSq = (pxKnowledge->m_xPosition - xOurPosition).MagnitudeSquared();
                if (fClosestMGVisionThreatDistSq > fDistanceSq) {
                    fClosestMGVisionThreatDistSq = fDistanceSq;
                    *m_pxBestMGThreatKnowledge = *pxKnowledge;
                }
            }
            if (pxKnowledge->m_uSourceClassification == SNIPER2_ENTITYCLASS_TANK || pxKnowledge->m_uSourceClassification == SNIPER2_ENTITYCLASS_TRUCK) {
                const float fDistanceSq = (pxKnowledge->m_xPosition - xOurPosition).MagnitudeSquared();
                if (fClosestTurretVisionThreatDistSq > fDistanceSq) {
                    fClosestTurretVisionThreatDistSq = fDistanceSq;
                    *m_pxBestTurretThreatKnowledge = *pxKnowledge;
                }
            }
        }
    }

    if (m_pxBestTurretThreatKnowledge->GetGuid() == 999u) {
        for (Asura_Hashed_List_It<Sniper2_Knowledge> xVisionIt(m_pxVision->GetList(), true); !xVisionIt.Done(); xVisionIt.Next()) {
            Sniper2_Knowledge *pxKnowledge = xVisionIt.GetCurrent();
            if (pxKnowledge != NULL) {
                if (pxKnowledge->m_uStateInformation != Sniper2_Knowledge::STATE_INFO_CURRENT && pxKnowledge->m_uStateInformation != Sniper2_Knowledge::STATE_INFO_HISTORICAL && pxKnowledge->m_uSourceClassification == SNIPER2_ENTITYCLASS_ACTOR) {
                    continue;
                }
                if (ShouldIgnoreKnowledge(pxKnowledge)) {
                    continue;
                }
                if (IsPriorityTarget(pxKnowledge->GetGuid())) {
                    *m_pxBestMGThreatKnowledge = *pxKnowledge;
                    *m_pxBestTurretThreatKnowledge = *pxKnowledge;
                    break;
                }
                const float fDistanceSq = (pxKnowledge->m_xPosition - xOurPosition).MagnitudeSquared();
                if (fClosestTurretVisionThreatDistSq > fDistanceSq) {
                    fClosestTurretVisionThreatDistSq = fDistanceSq;
                    *m_pxBestTurretThreatKnowledge = *pxKnowledge;
                }
            }
        }
    }

    if (m_pxBestTurretThreatKnowledge->GetGuid() != m_uLastTargetGuid && m_pxBestTurretThreatKnowledge->GetGuid() != 999u) {
        m_bTargetChanged = true;
    }
}







































// match: 0x014C5ED0
// Sniper2_Knowledge_System_Vehicle::UpdateBestTruckKnowledge
void Sniper2_Knowledge_System_Vehicle::UpdateBestTruckKnowledge()
{
    float fClosestVisionThreatDistSq = LargeFloat;
    const Asura_Vector_3 &xOurPosition = GetBrain().GetOwnerVehicle()->GetPosition();

    for (Asura_Hashed_List_It<Sniper2_Knowledge> xVisionIt(m_pxVision->GetList(), true); !xVisionIt.Done(); xVisionIt.Next()) {
        Sniper2_Knowledge *pxKnowledge = xVisionIt.GetCurrent();
        if (pxKnowledge != NULL) {
            const float fDistanceSq = (pxKnowledge->m_xPosition - xOurPosition).MagnitudeSquared();
            if (fClosestVisionThreatDistSq > fDistanceSq) {
                fClosestVisionThreatDistSq = fDistanceSq;
                *m_pxBestTruckThreatKnowledge = *pxKnowledge;
            }
        }
    }

    if (m_pxBestTruckThreatKnowledge->GetGuid() != 999u && !m_bSentEventOnThreat) {
        m_bSentEventOnThreat = true;
        GetBrain().GetOwnerVehicle()->SendMessagesForEvent(SNIPER2_ENTITY_EVENT_ONTHREAT);
    }
}








// match: 0x014C60F0
// Sniper2_Knowledge_System_Vehicle::IsMGThreatInBodyFOV
bool Sniper2_Knowledge_System_Vehicle::IsMGThreatInBodyFOV()
{
    if (m_pxVision != NULL) {
        Sniper2_Sense_Vision_Vehicle *pxVisionSense = static_cast<Sniper2_Sense_Vision_Vehicle *>(m_pxVision);
        if (pxVisionSense != NULL) {
            return pxVisionSense->IsPositioninBodyFOV(m_pxBestMGThreatKnowledge->m_xPosition);
        }
    }
    return false;
}





// match: 0x014C6170
// Sniper2_Knowledge_System_Vehicle::Shutdown
void Sniper2_Knowledge_System_Vehicle::Shutdown()
{
    switch (GetOwnerVehicle()->GetClassification()) {
    case SNIPER2_ENTITYCLASS_TANK:
        if (m_pxBestMGThreatKnowledge != NULL) {
            m_pxBestMGThreatKnowledge->Reset();
        }
        if (m_pxBestTurretThreatKnowledge != NULL) {
            m_pxBestTurretThreatKnowledge->Reset();
        }
        if (m_pxTurretShootAtKnowledge != NULL) {
            m_pxTurretShootAtKnowledge->Reset();
        }
        if (m_pxMGBodyShootAtKnowledge != NULL) {
            m_pxMGBodyShootAtKnowledge->Reset();
        }
        break;
    case SNIPER2_ENTITYCLASS_TRUCK:
        if (m_pxBestTruckThreatKnowledge != NULL) {
            m_pxBestTruckThreatKnowledge->Reset();
        }
        break;
    default:
        break;
    }

    if (m_pxBestMGThreatKnowledge != NULL) {
        DestroyKnowledge(m_pxBestMGThreatKnowledge);
        m_pxBestMGThreatKnowledge = NULL;
    }
    if (m_pxBestTurretThreatKnowledge != NULL) {
        DestroyKnowledge(m_pxBestTurretThreatKnowledge);
        m_pxBestTurretThreatKnowledge = NULL;
    }
    if (m_pxBestTruckThreatKnowledge != NULL) {
        DestroyKnowledge(m_pxBestTruckThreatKnowledge);
        m_pxBestTruckThreatKnowledge = NULL;
    }

    m_pxTurretShootAtKnowledge = NULL;
    m_pxMGBodyShootAtKnowledge = NULL;

    Sniper2_Knowledge_System::Shutdown();
}























// match: 0x014C6340
// Sniper2_Knowledge_System_Vehicle::AddNewKnowledge
void Sniper2_Knowledge_System_Vehicle::AddNewKnowledge(Sniper2_Knowledge *pxKnowledge)
{
    Sniper2_Sense_Vision_Vehicle *pxVisionSense = GetVehicleVisionSense();
    if (pxVisionSense != NULL) {
        pxVisionSense->AddNewKnowledgeToList(pxKnowledge);
    }
}



// match: 0x014C63B0
// Sniper2_Knowledge_System_Vehicle::HandleMessage
bool Sniper2_Knowledge_System_Vehicle::HandleMessage(const Asura_Message *pxMessage)
{
    return Sniper2_Knowledge_System::HandleMessage(pxMessage);
}


// match: 0x014C6410
// Sniper2_Knowledge_System_Vehicle::RenderDebugInfo
void Sniper2_Knowledge_System_Vehicle::RenderDebugInfo()
{
    Sniper2_Knowledge_System::RenderDebugInfo();
}


// match: 0x014C6460
// Sniper2_Knowledge_System_Vehicle::CreateVisionSense
Sniper2_Sense_Vision_Vehicle *Sniper2_Knowledge_System_Vehicle::CreateVisionSense()
{
    return new Sniper2_Sense_Vision_Vehicle(this);
}

// match: 0x014C6510
// Sniper2_Knowledge_System_Vehicle::CreateHearingSense
Sniper2_Sense_Hearing *Sniper2_Knowledge_System_Vehicle::CreateHearingSense()
{
    return NULL;
}


// match: 0x014C6550
// Sniper2_Knowledge_System_Vehicle::CreateTouchSense
Sniper2_Sense_Touch *Sniper2_Knowledge_System_Vehicle::CreateTouchSense()
{
    return new Sniper2_Sense_Touch(this);
}

// match: 0x014C6600
// Sniper2_Knowledge_System_Vehicle::UpdatePositionAndDirection
void Sniper2_Knowledge_System_Vehicle::UpdatePositionAndDirection(Asura_Vector_3 &xPosition, Asura_Vector_3 &xDirection)
{
    Asura_Vector_3 xOurPos = GetOwnerVehicle()->GetPosition();
    Asura_Matrix_3x3 xMat = GetOwnerVehicle()->GetOrientation();

    if (!m_bTweenStoreExists) {
        Sniper2_ClientEntity_Vehicle *pxClientVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(GetOwnerVehicle()->GetGuid());
        if (pxClientVehicle != NULL) {
            if (pxClientVehicle->GetAnimation() != NULL && pxClientVehicle->GetAnimation()->GetTweenStore() != NULL) {
                m_bTweenStoreExists = true;
            }
        }
    }

    if (GetOwnerVehicle()->GetClassification() == SNIPER2_ENTITYCLASS_TANK || GetOwnerVehicle()->GetClassification() == SNIPER2_ENTITYCLASS_ARMOUREDCAR) {
        Sniper2_Sense_Vision_Vehicle *pxVisionSense = static_cast<Sniper2_Sense_Vision_Vehicle *>(m_pxVision);
        if (pxVisionSense != NULL) {
            if (m_bTweenStoreExists) {
                if (!GetOwnerVehicle()->GetMarkerLocationFromHash(pxVisionSense->GetCupolaMarkerHash(), &xOurPos, &xMat, true, -1, false)) {
                    xOurPos.y -= 2.0f;
                }
            } else {
                xOurPos.y -= 2.0f;
            }
        }
    } else if (GetOwnerVehicle()->GetClassification() == SNIPER2_ENTITYCLASS_TRUCK) {
        if (m_bTweenStoreExists) {
            unsigned int uViewportHashID = 0x4753F8A6;
            if (!GetOwnerVehicle()->GetMarkerLocationFromHash(uViewportHashID, &xOurPos, &xMat, true, -1, false)) {
                xOurPos.y -= 2.0f;
            }
        } else {
            xOurPos.y -= 2.0f;
        }
    }

    xPosition = xOurPos;
    xDirection = Asura_Vector_3(xMat.e13, xMat.e23, xMat.e33);
}





















// match: 0x014C6B40
// Sniper2_Knowledge_System_Vehicle::UpdateOwnerVehicle
bool Sniper2_Knowledge_System_Vehicle::UpdateOwnerVehicle()
{
    m_pxOwnerVehicle = Sniper2_ServerEntity_Vehicle::FindEntity(GetBrain().GetOwnerGuid());
    ASURA_ASSERTF(m_pxOwnerVehicle, "UpdateOwnerVehicle() - Can not find our OwnerVehicle from Owner Guid: %u", GetBrain().GetOwnerGuid());
    return m_pxOwnerVehicle != NULL;
}

// match: 0x014C6C50
// Sniper2_Knowledge_System_Vehicle::GetVehicleVisionSense
Sniper2_Sense_Vision_Vehicle *Sniper2_Knowledge_System_Vehicle::GetVehicleVisionSense()
{
    return static_cast<Sniper2_Sense_Vision_Vehicle *>(m_pxVision);
}
