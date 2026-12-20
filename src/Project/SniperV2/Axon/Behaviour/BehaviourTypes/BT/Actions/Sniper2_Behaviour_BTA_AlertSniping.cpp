#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_AlertSniping.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_FireWeapon.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Maths.h"
#include "Core/Axon_Brain.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Cheat/Sniper2_Cheat_System.h"
#include "Entity/Asura_Entity.h"
#include "Entity/PhysicalObject/Actor/Sniper2_Actor_BrainInterface.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Network/Asura_Guid.h"
#include "Rendering/Asura_Font_System.h"

// data: 0x01A31C28
static float dbg_fOverLoadTimeout = 3.0f;
// data: 0x01A31C2C
static float dbg_fMinTimeToStayAtNewSniperPointAfterRelocate = 12.0f;
// data: 0x01A31C30
static float dbg_fCosAngle8Degrees = 0.990267992f;
// data: 0x01A31C34
static float dbg_fCosAngle11Degrees = 0.981627107f;
// data: 0x01A31C38
static float dbg_fCosAngle50Degrees = 0.642787576f;
// data: 0x01A31C3C
static float dbg_fMinTimeBetweenAdjustPosture = 5.0f;

// data: 0x01A31C40
static const char *s_aszStateStrings[Sniper2_Behaviour_BTA_AlertSniping::ALERTSNIPINGSTATE_NUM_STATES] = {
    "ALERTSNIPINGSTATE_SNIPING",
    "ALERTSNIPINGSTATE_MOVING_TO_LINKED_SNIPERPOINT"
};













// match: 0x01481DD0
Sniper2_Behaviour_BTA_AlertSniping::Sniper2_Behaviour_BTA_AlertSniping(Axon_Project_Brain &xBrain)
    : Axon_Behaviour_BTA_Base(1028u, xBrain)
    , m_eAlertSnipingState(ALERTSNIPINGSTATE_SNIPING)
    , m_eCurrentFOVSector(MAX_SNIPER_FOV_SECTORS)
    , m_eDesiredFOVSector(MAX_SNIPER_FOV_SECTORS)
    , m_eCurrentPosture(NUMBER_OF_FOV_POSTURES)
    , m_eDesiredPosture(NUMBER_OF_FOV_POSTURES)
    , m_uGuidToTarget(ASURA_GUID_UNREGISTERED)
    , m_fTimeToShootAtLastSeenTarget(0.0f)
    , m_pxCurrentSniperPoint(NULL)
    , m_fChangeLookDirectionTimer(0.0f)
    , m_fAdjustPostureTimer(0.0f)
    , m_fMinTimeToStayAtThisSniperPoint(0.0f)
    , m_xDesiredLookDirection(Asura_Maths::ZeroVector3)
{
}



// match: 0x01481FC0
bool Sniper2_Behaviour_BTA_AlertSniping::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == 1028u) ? true : Axon_Behaviour_BTA_Base::IsBaseOrDerivativeOf(uBehaviourType);
}


// match: 0x01482040
void Sniper2_Behaviour_BTA_AlertSniping::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > uCURRENT_CHUNK_VERSION) {


        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_AlertSniping::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    unsigned int uAlertSnipingState;
    xStream >> uAlertSnipingState;
    m_eAlertSnipingState = static_cast<eAlertSnipingState>(uAlertSnipingState);
    Axon_Behaviour_BTA_Base::ReadFromChunkStream(xStream);
}



// match: 0x014821B0
void Sniper2_Behaviour_BTA_AlertSniping::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << static_cast<unsigned int>(m_eAlertSnipingState);
    Axon_Behaviour_BTA_Base::WriteToChunkStream(xStream);
}




// match: 0x01482230
bool Sniper2_Behaviour_BTA_AlertSniping::Activate()
{
    bool bOk = Axon_Behaviour::Activate();
    if (bOk) {
        if (GetAlertSnipingState() == ALERTSNIPINGSTATE_MOVING_TO_LINKED_SNIPERPOINT) {
            bOk = false;
        }
    }

    if (bOk) {
        SetAlertSnipingState(ALERTSNIPINGSTATE_SNIPING);
        m_pxCurrentSniperPoint = Sniper2_ServerNode_SniperPoint::FindEntity(GetProjectBrain().GetCurrentSniperPointGuid());
        if (!IsCurrentSniperPointOk() || !GetInitialSnipingSectorAndPostureFromActor()) {
            bOk = false;
        } else {
            GetProjectBrain().GenerateNumShotsBeforeRelocateFromMinMax();
            ResetChangeLookDirectionTimer();
            m_fMinTimeToStayAtThisSniperPoint = 0.0f;
            m_uGuidToTarget = ASURA_GUID_UNREGISTERED;
            m_fTimeToShootAtLastSeenTarget = 0.0f;
        }
        m_fAdjustPostureTimer = 0.0f;
    }

    if (!bOk) {
        SetFinished(true);
        SetInError(true);
    }

    return bOk;
}














// match: 0x01482520
void Sniper2_Behaviour_BTA_AlertSniping::Deactivate()
{
    if (GetAlertSnipingState() == ALERTSNIPINGSTATE_MOVING_TO_LINKED_SNIPERPOINT) {
        GetProjectBrain().SetCurrentSniperPointGuid(ASURA_GUID_UNREGISTERED);
        SetAlertSnipingState(ALERTSNIPINGSTATE_SNIPING);
    }

    if (m_pxCurrentSniperPoint != NULL) {
        m_pxCurrentSniperPoint->SetIsOccupied(false);
    }

    GetProjectBrain().GetActor().SetAiming(false);

    DestroyChildWithType(1002u, true, false);
    DestroyChildWithType(5u, true, false);

    Axon_Behaviour::Deactivate();
}










// match: 0x014826D0
bool Sniper2_Behaviour_BTA_AlertSniping::GetInitialSnipingSectorAndPostureFromActor()
{
    if (m_pxCurrentSniperPoint == NULL) {
        return false;
    }

    m_eCurrentPosture = Sniper2_ServerNode_SniperPoint::GetSniperPointPostureFromActorStanceEnum(GetProjectBrain().GetActor().GetStance());
    const Sniper2_ServerEntity_Actor *pxTargetActor = Sniper2_ServerEntity_Actor::FindEntity(GetProjectBrain().GetBestTargetGuid());
    if (pxTargetActor != NULL) {
        SNIPER_FOV_SECTOR eTargetSeenFOVSector;
        SNIPER_FOV_SECTOR_POSTURE eTargetSeenPosture;
        if (m_pxCurrentSniperPoint->IsTargetVisibleFromThisSniperPoint(pxTargetActor->GetGuid(), GetProjectBrain().GetActor().GetGuid(), eTargetSeenFOVSector, eTargetSeenPosture)) {
            m_eDesiredFOVSector = eTargetSeenFOVSector;
            m_eDesiredPosture = eTargetSeenPosture;
            Asura_Vector_3 xTargetEyesPosition;
            pxTargetActor->GetEyesPosition(xTargetEyesPosition, true);
            Asura_Vector_3 xEyesPosition;
            GetBrain().GetPosition(xEyesPosition, 0x2FBC62);
            m_xDesiredLookDirection = xTargetEyesPosition - xEyesPosition;
            m_xDesiredLookDirection.Normalise();
            AdjustPostureForAngleToTarget(pxTargetActor->GetGuid(), m_eDesiredPosture);
        }
    }

    if (m_eDesiredFOVSector == MAX_SNIPER_FOV_SECTORS) {
        Asura_Matrix_3x3 xActorOriMat(GetProjectBrain().GetActor().GetOrientation());
        Asura_Vector_3 xActorOriVec = xActorOriMat.GetColumn2();
        SNIPER_FOV_SECTOR eFoundFOVSector = MAX_SNIPER_FOV_SECTORS;
        if (m_pxCurrentSniperPoint->HasPostureForSectorWithThisDirection(m_eCurrentPosture, xActorOriVec, eFoundFOVSector)) {
            m_eDesiredFOVSector = eFoundFOVSector;
            m_eDesiredPosture = m_eCurrentPosture;
            m_xDesiredLookDirection = xActorOriVec;
        } else {
            Asura_Matrix_3x3 xSniperPointOriMat;
            m_pxCurrentSniperPoint->GetOrientation(xSniperPointOriMat);
            Asura_Vector_3 xSniperPointOriVec = xSniperPointOriMat.GetColumn2();
            for (int iPosture = NUMBER_OF_FOV_POSTURES - 1; iPosture >= 0; --iPosture) {
                SNIPER_FOV_SECTOR_POSTURE ePostureToCheck = static_cast<SNIPER_FOV_SECTOR_POSTURE>(iPosture);
                if (m_pxCurrentSniperPoint->HasPostureForSectorWithThisDirection(ePostureToCheck, xSniperPointOriVec, eFoundFOVSector)) {
                    m_eDesiredFOVSector = eFoundFOVSector;
                    m_eDesiredPosture = ePostureToCheck;
                    m_xDesiredLookDirection = xSniperPointOriVec;
                    break;
                }
            }
        }
    }

    if (m_eDesiredFOVSector == MAX_SNIPER_FOV_SECTORS) {
        return false;
    }

    GetBrain().SetLookDirection(m_xDesiredLookDirection, Axon_Brain::SetParams(false, 1u));
    m_eCurrentFOVSector = m_eDesiredFOVSector;

    if (m_eCurrentPosture != m_eDesiredPosture) {
        GetProjectBrain().GetActor().SetStance(Sniper2_ServerNode_SniperPoint::GetActorStanceEnumFromSniperPointPosture(m_eDesiredPosture), NULL, false);
        m_eCurrentPosture = m_eDesiredPosture;
    }

    return true;
}































// match: 0x01482DB0
bool Sniper2_Behaviour_BTA_AlertSniping::IsCurrentSniperPointOk()
{
    if (m_pxCurrentSniperPoint != NULL && m_pxCurrentSniperPoint->IsEntityActive()) {
        if (m_pxCurrentSniperPoint->GetGuid() != GetProjectBrain().GetCurrentSniperPointGuid()) {
            SetInError(true);
            return false;
        }
    } else {
        GetProjectBrain().SetCurrentSniperPointGuid(ASURA_GUID_UNREGISTERED);
        return false;
    }

    return true;
}






// match: 0x01482E80
void Sniper2_Behaviour_BTA_AlertSniping::ResetChangeLookDirectionTimer()
{
    m_fChangeLookDirectionTimer = Asura_Random::GetFloat(5.0f, 9.0f);
}
// match: 0x01482EF0
bool Sniper2_Behaviour_BTA_AlertSniping::GetTargetPosition(Asura_Vector_3 &xTargetPosition, const unsigned int uTargetGuid) const
{
    const Asura_Entity_Server *pxServerTarget = Asura_Entity_Server::FindEntity(uTargetGuid, true);
    if (pxServerTarget != NULL) {
        const Sniper2_ServerEntity_Actor *pxActorTarget = Sniper2_ServerEntity_Actor::FindEntity(uTargetGuid);
        if (pxActorTarget != NULL) {
            pxActorTarget->GetEyesPosition(xTargetPosition, true);
            return true;
        } else {
            Asura_Any_Type xAnyType;
            if (pxServerTarget->GetProperty(0x2A6AF24, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(xTargetPosition)) {
                return true;
            }
        }
    }
    return false;
}










// match: 0x01483050
void Sniper2_Behaviour_BTA_AlertSniping::UpdateTargetKnowledge()
{
    m_uGuidToTarget = ASURA_GUID_UNREGISTERED;
    const unsigned int uTargetGuid = GetProjectBrain().GetBestTargetGuid();
    const Sniper2_ServerEntity_Actor *pxActorTarget = Sniper2_ServerEntity_Actor::FindEntity(uTargetGuid);
    const bool bTargetIsActorType = (pxActorTarget != NULL);
    if (bTargetIsActorType && pxActorTarget->IsPlayer() && Sniper2_Cheat_System::IsCheatActive(0xB902289B)) {
        return;
    }

    const bool bCanMoveToLinkedSniperPoint = (m_fMinTimeToStayAtThisSniperPoint < 0.0f);
    bool bCanSeeTargetFromThisSniperPoint = false;

    if (uTargetGuid != ASURA_GUID_UNREGISTERED && bTargetIsActorType && m_pxCurrentSniperPoint != NULL) {
        if (GetBrain().CanSee(uTargetGuid, 1.0f)) {
            AdjustPostureForAngleToTarget(uTargetGuid, m_eCurrentPosture);
            bCanSeeTargetFromThisSniperPoint = true;
            m_fTimeToShootAtLastSeenTarget = GetProjectBrain().GetSniperTimeShootLastSeenTarget();
        } else {
            SNIPER_FOV_SECTOR eTargetSeenFOVSector = MAX_SNIPER_FOV_SECTORS;
            SNIPER_FOV_SECTOR_POSTURE eTargetSeenPosture;
            if (m_pxCurrentSniperPoint != NULL && GetAlertSnipingState() != ALERTSNIPINGSTATE_MOVING_TO_LINKED_SNIPERPOINT) {
                if (m_pxCurrentSniperPoint->IsTargetVisibleFromThisSniperPoint(uTargetGuid, GetProjectBrain().GetActor().GetGuid(), eTargetSeenFOVSector, eTargetSeenPosture)) {
                    AdjustPostureForAngleToTarget(uTargetGuid, m_eCurrentPosture);
                    bCanSeeTargetFromThisSniperPoint = true;
                } else if (bCanMoveToLinkedSniperPoint && m_pxCurrentSniperPoint->IsTargetVisibleFromLinkedSniperPoint(uTargetGuid, m_uLinkedSniperPointToMoveTo, eTargetSeenFOVSector, eTargetSeenPosture)) {
                    m_eDesiredFOVSector = eTargetSeenFOVSector;
                    m_eDesiredPosture = eTargetSeenPosture;
                    SwitchToState(ALERTSNIPINGSTATE_MOVING_TO_LINKED_SNIPERPOINT);
                }
            }
        }
    } else {
        const Asura_Entity_Server *pxServerTarget = Asura_Entity_Server::FindEntity(uTargetGuid, true);
        if (pxServerTarget != NULL) {
            bCanSeeTargetFromThisSniperPoint = true;
        }
    }

    if (bCanSeeTargetFromThisSniperPoint || m_fTimeToShootAtLastSeenTarget > 0.0f) {
        GetProjectBrain().SetAISniperShouldMiss(!bCanSeeTargetFromThisSniperPoint);
        m_uGuidToTarget = uTargetGuid;
    }
}







































// match: 0x014834A0
// stop: CRC: relocation CRC mismatch on RTC $LN labels (0x16465C87 vs 0x4D84ED7A); bytes and all referents identical
void Sniper2_Behaviour_BTA_AlertSniping::AdjustPostureForAngleToTarget(const unsigned int uTargetGuid, SNIPER_FOV_SECTOR_POSTURE eCurrentPosture)
{
    if (m_fAdjustPostureTimer > 0.0f) {
        return;
    }

    Sniper2_ServerEntity_Actor *pxTargetActor = Sniper2_ServerEntity_Actor::FindEntity(uTargetGuid);
    if (pxTargetActor != NULL) {
        Asura_Vector_3 xTargetPosition;
        pxTargetActor->GetEyesPosition(xTargetPosition, true);
        Asura_Vector_3 xMuzzlePosition;
        const bool bFoundMuzzle = GetProjectBrain().GetInterface().GetMarkerLocationFromHash(0x1A7D2, &xMuzzlePosition, NULL, true, -1);
        if (bFoundMuzzle) {
            Asura_Vector_3 xTargetPositionWithMuzzleYOffset(xTargetPosition);
            xTargetPositionWithMuzzleYOffset.SetY(xMuzzlePosition.GetY());

            Asura_Vector_3 xMuzzleToTargetVec = xTargetPosition - xMuzzlePosition;
            Asura_Vector_3 xMuzzleToTargetMuzzleYOffsetVec = xTargetPositionWithMuzzleYOffset - xMuzzlePosition;
            xMuzzleToTargetVec.Normalise();
            xMuzzleToTargetMuzzleYOffsetVec.Normalise();

            const float fDot = xMuzzleToTargetVec * xMuzzleToTargetMuzzleYOffsetVec;

            SNIPER_FOV_SECTOR eFoundFOVSector = MAX_SNIPER_FOV_SECTORS;
            const bool bCanProne = m_pxCurrentSniperPoint->HasPostureForSectorWithThisDirection(SNIPER_FOV_PRONE, m_xDesiredLookDirection, eFoundFOVSector);
            const bool bCanCrouch = m_pxCurrentSniperPoint->HasPostureForSectorWithThisDirection(SNIPER_FOV_CROUCH, m_xDesiredLookDirection, eFoundFOVSector);
            const bool bCanStand = m_pxCurrentSniperPoint->HasPostureForSectorWithThisDirection(SNIPER_FOV_STAND, m_xDesiredLookDirection, eFoundFOVSector);

            SNIPER_FOV_SECTOR_POSTURE eOldDesiredPosture = m_eDesiredPosture;

            switch (eCurrentPosture) {
            case SNIPER_FOV_PRONE:
                if (fDot <= dbg_fCosAngle11Degrees && fDot >= dbg_fCosAngle50Degrees) {
                    if (xMuzzlePosition.y > xTargetPosition.y || fDot <= GetProjectBrain().GetCosineProneSniperMaxAngleToTarget()) {
                        if (bCanCrouch) {
                            m_eDesiredPosture = SNIPER_FOV_CROUCH;
                        } else if (bCanStand) {
                            m_eDesiredPosture = SNIPER_FOV_STAND;
                        }
                    }
                } else if (fDot <= dbg_fCosAngle50Degrees) {
                    if (bCanStand) {
                        m_eDesiredPosture = SNIPER_FOV_STAND;
                    } else if (bCanCrouch) {
                        m_eDesiredPosture = SNIPER_FOV_CROUCH;
                    }
                }
                break;

            case SNIPER_FOV_CROUCH:
                if (bCanProne && fDot > dbg_fCosAngle8Degrees) {
                    m_eDesiredPosture = SNIPER_FOV_PRONE;
                } else if (bCanStand && fDot <= dbg_fCosAngle50Degrees) {
                    m_eDesiredPosture = SNIPER_FOV_STAND;
                }
                break;

            case SNIPER_FOV_STAND:
                if (bCanProne && fDot > dbg_fCosAngle8Degrees) {
                    m_eDesiredPosture = SNIPER_FOV_PRONE;
                } else if (bCanCrouch && fDot <= dbg_fCosAngle11Degrees && fDot >= dbg_fCosAngle50Degrees) {
                    m_eDesiredPosture = SNIPER_FOV_CROUCH;
                }
                break;
            }

            if (eOldDesiredPosture != m_eDesiredPosture) {
                m_fAdjustPostureTimer = dbg_fMinTimeBetweenAdjustPosture;
            }
        }
    }
}









































// match: 0x01483A30
void Sniper2_Behaviour_BTA_AlertSniping::UpdateMovingToLinkedSniperPoint()
{
    bool bErrorMovingToLinkedSniperPoint = false;
    Axon_Behaviour_Movement *pxMovement = static_cast<Axon_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, 5u, false));
    if (pxMovement == NULL || pxMovement->IsInError()) {
        bErrorMovingToLinkedSniperPoint = true;
    } else if (pxMovement->IsFinished()) {
        UpdateTargetKnowledge();
        if (GetInitialSnipingSectorAndPostureFromActor()) {
            GetProjectBrain().GenerateNumShotsBeforeRelocateFromMinMax();
            SwitchToState(ALERTSNIPINGSTATE_SNIPING);
        } else {
            bErrorMovingToLinkedSniperPoint = true;
        }
    }

    if (bErrorMovingToLinkedSniperPoint) {
        SetInError(true);
        SetFinished(true);
    }
}















// match: 0x01483B30
void Sniper2_Behaviour_BTA_AlertSniping::UpdateAimAtTarget(const float fTimeslice)
{
    m_fChangeLookDirectionTimer -= fTimeslice;
    if (m_eCurrentPosture != m_eDesiredPosture) {
        GetProjectBrain().GetActor().SetStance(Sniper2_ServerNode_SniperPoint::GetActorStanceEnumFromSniperPointPosture(m_eDesiredPosture), NULL, false);
        m_eCurrentPosture = m_eDesiredPosture;
    }

    Asura_Vector_3 xTargetEyePosition;
    if (m_uGuidToTarget != ASURA_GUID_UNREGISTERED) {
        if (GetTargetPosition(xTargetEyePosition, m_uGuidToTarget)) {
            Asura_Vector_3 xOurEyePosition;
            GetBrain().GetPosition(xOurEyePosition, 0x2FBC62);
            m_xDesiredLookDirection = xTargetEyePosition - xOurEyePosition;
            m_xDesiredLookDirection.Normalise();
            GetBrain().SetLookDirection(m_xDesiredLookDirection, Axon_Brain::SetParams(true, 1u));
            return;
        }
    }

    if (m_pxCurrentSniperPoint != NULL && m_fChangeLookDirectionTimer < 0.0f) {
        bool bFoundNewFOVSectorOk = false;
        Asura_Vector_3 xCurrentLookDirection;
        GetBrain().GetLookDirection(xCurrentLookDirection);
        SNIPER_FOV_SECTOR eNewFOVSector = m_pxCurrentSniperPoint->GetRandomActiveSector(m_eCurrentPosture, xCurrentLookDirection);
        if (eNewFOVSector != MAX_SNIPER_FOV_SECTORS) {
            bFoundNewFOVSectorOk = m_pxCurrentSniperPoint->GetRandomDirectionInSector(m_eCurrentPosture, eNewFOVSector, m_xDesiredLookDirection);
            if (bFoundNewFOVSectorOk) {
                GetBrain().SetLookDirection(m_xDesiredLookDirection, Axon_Brain::SetParams(false, 1u));
                ResetChangeLookDirectionTimer();
            }
        }

        if (!bFoundNewFOVSectorOk) {
            SetFinished(true);
            SetInError(true);
        }
    }
}














// match: 0x01483EF0
// stop: CRC: relocation CRC mismatch on RTC $LN labels (0xE7B867C9 vs 0x1483DE05); bytes and all referents identical
void Sniper2_Behaviour_BTA_AlertSniping::UpdateShouldRelocateCheck()
{
    if (GetProjectBrain().GetNumShotsBeforeRelocate() > 0) {
        return;
    }

    const unsigned int uTargetGuid = GetProjectBrain().GetBestTargetGuid();
    if (m_pxCurrentSniperPoint != NULL && uTargetGuid != ASURA_GUID_UNREGISTERED) {
        unsigned int auTargetVisibleAtLinkedSniperPoints[10];
        const unsigned int uNumLinkedSniperPoints = m_pxCurrentSniperPoint->GetNumLinkedSniperPoints();
        unsigned int uNumActiveLinkedSniperPoints = 0u;
        unsigned int uNumTargetVisibleAtLinkedSniperPoints = 0u;

        for (unsigned int u = 0u; u < uNumLinkedSniperPoints; ++u) {
            const unsigned int uLinkedGuid = m_pxCurrentSniperPoint->GetLinkedSniperPointGuid(u);
            const Sniper2_ServerNode_SniperPoint *pxLinkedSniperPoint = Sniper2_ServerNode_SniperPoint::FindEntity(uLinkedGuid);
            if (pxLinkedSniperPoint != NULL && pxLinkedSniperPoint->IsEntityActive() && !pxLinkedSniperPoint->IsOccupied()) {
                ++uNumActiveLinkedSniperPoints;
                SNIPER_FOV_SECTOR eTargetSeenFOVSector = MAX_SNIPER_FOV_SECTORS;
                SNIPER_FOV_SECTOR_POSTURE eTargetSeenPosture;
                if (pxLinkedSniperPoint->IsTargetVisibleFromThisSniperPoint(uTargetGuid, ASURA_GUID_UNREGISTERED, eTargetSeenFOVSector, eTargetSeenPosture)) {
                    auTargetVisibleAtLinkedSniperPoints[uNumTargetVisibleAtLinkedSniperPoints] = uLinkedGuid;
                    ++uNumTargetVisibleAtLinkedSniperPoints;
                }
            }
        }

        if (uNumTargetVisibleAtLinkedSniperPoints > 0u) {
            const unsigned int uRandLinkedSniperPoint = Asura_Random::GetIntU(0u, uNumTargetVisibleAtLinkedSniperPoints - 1);
            m_uLinkedSniperPointToMoveTo = auTargetVisibleAtLinkedSniperPoints[uRandLinkedSniperPoint];
            const Sniper2_ServerNode_SniperPoint *pxLinkedSniperPointToMoveTo = Sniper2_ServerNode_SniperPoint::FindEntity(m_uLinkedSniperPointToMoveTo);
            if (pxLinkedSniperPointToMoveTo != NULL) {
                SNIPER_FOV_SECTOR eTargetSeenFOVSector = MAX_SNIPER_FOV_SECTORS;
                SNIPER_FOV_SECTOR_POSTURE eTargetSeenPosture;
                if (pxLinkedSniperPointToMoveTo->IsTargetVisibleFromThisSniperPoint(uTargetGuid, ASURA_GUID_UNREGISTERED, eTargetSeenFOVSector, eTargetSeenPosture)) {
                    m_eDesiredFOVSector = eTargetSeenFOVSector;
                    m_eDesiredPosture = eTargetSeenPosture;
                    m_fMinTimeToStayAtThisSniperPoint = dbg_fMinTimeToStayAtNewSniperPointAfterRelocate;
                    SwitchToState(ALERTSNIPINGSTATE_MOVING_TO_LINKED_SNIPERPOINT);
                }
            }
            return;
        }

        if (uNumActiveLinkedSniperPoints > 0u) {
            unsigned int uNearestActiveLinkedSniperPointGuid = ASURA_GUID_UNREGISTERED;
            float fNearestActiveLinkedSniperPointDist = LargeFloat;
            Asura_Vector_3 xCurrentSniperPointPos(m_pxCurrentSniperPoint->GetPosition());

            for (unsigned int u = 0u; u < uNumLinkedSniperPoints; ++u) {
                const unsigned int uLinkedGuid = m_pxCurrentSniperPoint->GetLinkedSniperPointGuid(u);
                const Sniper2_ServerNode_SniperPoint *pxLinkedSniperPoint = Sniper2_ServerNode_SniperPoint::FindEntity(uLinkedGuid);
                if (pxLinkedSniperPoint != NULL && pxLinkedSniperPoint->IsEntityActive()) {
                    Asura_Vector_3 xVecToLinkedSniperPoint = pxLinkedSniperPoint->GetPosition() - xCurrentSniperPointPos;
                    const float fDistToLinkedSniperPoint = xVecToLinkedSniperPoint.Magnitude();
                    if (fDistToLinkedSniperPoint < fNearestActiveLinkedSniperPointDist) {
                        fNearestActiveLinkedSniperPointDist = fDistToLinkedSniperPoint;
                        uNearestActiveLinkedSniperPointGuid = uLinkedGuid;
                    }
                }
            }

            if (uNearestActiveLinkedSniperPointGuid != ASURA_GUID_UNREGISTERED) {
                m_uLinkedSniperPointToMoveTo = uNearestActiveLinkedSniperPointGuid;
                m_eDesiredFOVSector = MAX_SNIPER_FOV_SECTORS;
                m_eDesiredPosture = NUMBER_OF_FOV_POSTURES;
                m_fMinTimeToStayAtThisSniperPoint = dbg_fMinTimeToStayAtNewSniperPointAfterRelocate;
                SwitchToState(ALERTSNIPINGSTATE_MOVING_TO_LINKED_SNIPERPOINT);
            }
        }
    }
}

































// match: 0x014844D0
// stop: CRC: relocation CRC mismatch on RTC $LN labels (0x13C1046D vs 0xDA156FB7); bytes and all referents identical
void Sniper2_Behaviour_BTA_AlertSniping::UpdateShootAtTarget(const float)
{
    Sniper2_Behaviour_BTA_FireWeapon *pxFireWeaponAction = static_cast<Sniper2_Behaviour_BTA_FireWeapon *>(Axon_Behaviour::GetChildWithType(this, 1002u, false));
    if (m_uGuidToTarget != ASURA_GUID_UNREGISTERED) {
        if (pxFireWeaponAction == NULL) {
            Asura_Vector_3 xCurrentAimDirection;
            Asura_Matrix_3x3 xMuzzleOri;
            if (!GetProjectBrain().GetInterface().GetMarkerLocationFromHash(0x1A7D2, NULL, &xMuzzleOri, true, -1)) {
                GetBrain().GetLookDirection(xCurrentAimDirection);
            } else {
                xCurrentAimDirection = xMuzzleOri.GetColumn2();
            }

            float fDot = 0.0f;
            if (GetProjectBrain().GetActor().GetStance() == SNIPER2_PRONE) {
                Asura_Vector_3 xDesiredLookDirectionZeroY(m_xDesiredLookDirection.x, 0.0f, m_xDesiredLookDirection.z);
                Asura_Vector_3 xCurrentAimDirectionZeroY(xCurrentAimDirection.x, 0.0f, xCurrentAimDirection.z);
                xDesiredLookDirectionZeroY.Normalise();
                xCurrentAimDirectionZeroY.Normalise();
                fDot = xDesiredLookDirectionZeroY * xCurrentAimDirectionZeroY;
            } else {
                fDot = m_xDesiredLookDirection * xCurrentAimDirection;
            }

            if (fDot > 0.990199983f) {
                pxFireWeaponAction = static_cast<Sniper2_Behaviour_BTA_FireWeapon *>(CreateChildWithType(1002u, NULL, true));
            }
        }
        return;
    }

    if (pxFireWeaponAction != NULL) {
        DestroyChildWithType(1002u, true, false);
    }
}



















// match: 0x014847E0
// stop: CRC: relocation CRC mismatch on RTC $LN labels (0x009A3E1A vs 0xCA1C0C7C); bytes and all referents identical
void Sniper2_Behaviour_BTA_AlertSniping::SwitchToState(Sniper2_Behaviour_BTA_AlertSniping::eAlertSnipingState eNextState)
{
    switch (m_eAlertSnipingState) {
    case ALERTSNIPINGSTATE_SNIPING:
        DestroyChildWithType(1002u, true, false);
        break;
    case ALERTSNIPINGSTATE_MOVING_TO_LINKED_SNIPERPOINT:
        DestroyChildWithType(5u, true, false);
        break;
    }

    m_eAlertSnipingState = eNextState;

    switch (eNextState) {
    case ALERTSNIPINGSTATE_MOVING_TO_LINKED_SNIPERPOINT:
        {
            Axon_Behaviour_Movement *pxMovement = static_cast<Axon_Behaviour_Movement *>(CreateChildWithType(5u, NULL, true));
            Sniper2_ServerNode_SniperPoint *pxLinkedSniperPointToMoveTo = Sniper2_ServerNode_SniperPoint::FindEntity(m_uLinkedSniperPointToMoveTo);
            if (pxLinkedSniperPointToMoveTo != NULL && pxMovement != NULL) {
                if (pxMovement->FindPathTo(pxLinkedSniperPointToMoveTo->GetPosition())) {
                    if (m_pxCurrentSniperPoint != NULL) {
                        m_pxCurrentSniperPoint->SetIsOccupied(false);
                    }
                    m_pxCurrentSniperPoint = pxLinkedSniperPointToMoveTo;
                    m_pxCurrentSniperPoint->SetIsOccupied(true);

                    const unsigned int uCurrentSniperPoint = m_pxCurrentSniperPoint->GetGuid();
                    GetProjectBrain().SetCurrentSniperPointGuid(uCurrentSniperPoint);
                    Asura_GuidAndUserData xCurrentSniperPoint(uCurrentSniperPoint, 32777);
                    GetProjectBrain().SetProperty(0x9C9A3590, Asura_Any_Type(xCurrentSniperPoint), Asura_Any_Type::s_xEmpty);

                    m_uLinkedSniperPointToMoveTo = ASURA_GUID_UNREGISTERED;
                    pxMovement->StartPathTraversal();
                    m_fTimeToShootAtLastSeenTarget = 0.0f;
                    return;
                }
            }
            SetFinished(true);
            SetInError(true);
        }
        break;
    }
}
































// match: 0x01484AD0
void Sniper2_Behaviour_BTA_AlertSniping::Update(const float fTimeslice)
{
    if (!IsCurrentSniperPointOk()) {
        SetFinished(true);
    }

    switch (GetAlertSnipingState()) {
    case ALERTSNIPINGSTATE_SNIPING:
        {
            m_fMinTimeToStayAtThisSniperPoint -= fTimeslice;
            m_fAdjustPostureTimer -= fTimeslice;
            m_fTimeToShootAtLastSeenTarget -= fTimeslice;

            UpdateTargetKnowledge();
            UpdateAimAtTarget(fTimeslice);
            UpdateShootAtTarget(fTimeslice);
            UpdateShouldRelocateCheck();

            if (GetProjectBrain().ShouldSniperDoGlint()) {
                GetProjectBrain().SniperDoGlint();
            }
        }
        break;

    case ALERTSNIPINGSTATE_MOVING_TO_LINKED_SNIPERPOINT:
        {
            UpdateMovingToLinkedSniperPoint();
        }
        break;

    default:
        {





            ASURA_ASSERT(false, "niper2_Behaviour_BTA_AlertSniping::PerFrameUpdate - Bad Alert Sniping State");
            SetInError(true);
            SetFinished(true);
        }
        break;
    }

    GetProjectBrain().GetActor().SetAiming(m_uGuidToTarget != ASURA_GUID_UNREGISTERED && GetAlertSnipingState() == ALERTSNIPINGSTATE_SNIPING);
    Axon_Behaviour::PerFrameUpdate(fTimeslice);
}










// match: 0x01484D20
void Sniper2_Behaviour_BTA_AlertSniping::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s - State: %s", GetParams().GetName(), s_aszStateStrings[GetAlertSnipingState()]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
