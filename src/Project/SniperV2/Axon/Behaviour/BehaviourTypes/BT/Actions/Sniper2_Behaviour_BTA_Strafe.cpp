#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_Strafe.h"
#include "AI/Asura_AI_Navigation.h"
#include "AI/Asura_Nav_Types.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_Strafe.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_LOS.h"

#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Network/Asura_Guid.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "Rendering/Asura_Font_System.h"

















































// match: 0x01496FD0
Sniper2_Behaviour_BTA_Strafe::Sniper2_Behaviour_BTA_Strafe(Axon_Brain &xBrain)
    : PARENT(1030u, xBrain), m_xTargetPosition(Asura_Maths::ZeroVector3), m_xStrafeToPosition(Asura_Maths::ZeroVector3), m_ePathfindingStatus(SNIPER2_STRAFE_IDLE)
{
    SetRequestUpdateOnFinish(true);
}

// match: 0x014971A0
bool Sniper2_Behaviour_BTA_Strafe::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == 1030u) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x01497220
void Sniper2_Behaviour_BTA_Strafe::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_Strafe::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    xReadHelper.Read<Asura_Vector_3>(1u, m_xTargetPosition);
    xReadHelper.Read<Asura_Vector_3>(1u, m_xStrafeToPosition);
    Asura_ReadFromStream_Enum_Wrapper<StrafePathfindingStatus> xEnumWrapper(m_ePathfindingStatus);
    xReadHelper.Read(1u, xEnumWrapper);
}

// match: 0x014973D0
void Sniper2_Behaviour_BTA_Strafe::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_xTargetPosition;
    xStream << m_xStrafeToPosition;
    Asura_WriteToStream_Enum_Wrapper<StrafePathfindingStatus> xEnumWrapper(m_ePathfindingStatus);
    xStream << xEnumWrapper;
}

// match: 0x014974C0
bool Sniper2_Behaviour_BTA_Strafe::Activate()
{
    bool bOk = Axon_Behaviour::Activate();
    m_ePathfindingStatus = SNIPER2_STRAFE_IDLE;

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(1030u)) {
        return false;
    }

    const Sniper2_BehaviourParams_BTA_Strafe &xStrafeParams = static_cast<const Sniper2_BehaviourParams_BTA_Strafe &>(xParams);

    Asura_Any_Type xAny;
    if (!xStrafeParams.m_xTargetPosition.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty)
        || !xAny.CopyTo<Asura_Vector_3>(m_xTargetPosition)) {
        return false;
    }

    bool bBackwards = false;
    if (!xStrafeParams.m_xPreferBackwards.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty)
        || !xAny.CopyTo<bool>(bBackwards)) {
        return false;
    }

    bool bBackValid = false;
    Asura_Vector_3 xBackStrafePosition(Asura_Maths::ZeroVector3);
    if (bBackwards) {
        bBackValid = CalculateStrafeToPosition(SNIPER2_STRAFE_BACK, xBackStrafePosition);
    }

    if (bBackwards && bBackValid) {
        m_xStrafeToPosition = xBackStrafePosition;
    } else {
        Asura_Vector_3 xLeftStrafePosition(Asura_Maths::ZeroVector3);
        Asura_Vector_3 xRightStrafePosition(Asura_Maths::ZeroVector3);
        bool bLeftValid = CalculateStrafeToPosition(SNIPER2_STRAFE_LEFT, xLeftStrafePosition);
        bool bRightValid = CalculateStrafeToPosition(SNIPER2_STRAFE_RIGHT, xRightStrafePosition);
        if (!bLeftValid && !bRightValid) {
            return false;
        }
        if (bLeftValid != bRightValid) {
            if (bLeftValid) {
                m_xStrafeToPosition = xLeftStrafePosition;
            } else {
                m_xStrafeToPosition = xRightStrafePosition;
            }
        } else {
            StrafePositionScore eLeftScore = ScoreTargetPosition(xLeftStrafePosition);
            StrafePositionScore eRightScore = ScoreTargetPosition(xRightStrafePosition);
            if (eLeftScore < eRightScore) {
                m_xStrafeToPosition = xLeftStrafePosition;
            } else if (eRightScore < eLeftScore) {
                m_xStrafeToPosition = xRightStrafePosition;
            } else {
                m_xStrafeToPosition = (Asura_Random::GetFloat() < 0.5f) ? xLeftStrafePosition : xRightStrafePosition;
            }
        }
    }

    Axon_Behaviour_Movement *pxMovementChild = static_cast<Axon_Behaviour_Movement *>(CreateChildWithType(5u, NULL, true));
    if (pxMovementChild != NULL) {
        Asura_Navigation::NavigationFunctor::Status eStatus = pxMovementChild->AsynchFindPathTo(m_xStrafeToPosition);
        if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR) {
            bOk = false;
        } else if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) {
            bOk = pxMovementChild->StartPathTraversal();
            m_ePathfindingStatus = SNIPER2_STRAFE_TRAVERSING;
        } else {
            m_ePathfindingStatus = SNIPER2_STRAFE_WORKING;
        }
    } else {
        bOk = false;
    }

    if (!bOk) {
        SetFinished(true);
        SetInError(true);
    }

    return bOk;
}

// match: 0x01497A50
void Sniper2_Behaviour_BTA_Strafe::Deactivate()
{
    DestroyChildWithType(5u, true, false);
    m_ePathfindingStatus = SNIPER2_STRAFE_IDLE;
    Axon_Behaviour::Deactivate();
}

















































// match: 0x01497AC0
void Sniper2_Behaviour_BTA_Strafe::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    Axon_Behaviour_Movement *pxMovementChild = static_cast<Axon_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, 5u, false));
    if (pxMovementChild == NULL) {
        SetInError(true);
        SetFinished(true);
        return;
    }

    if (IsFinished()) {
        return;
    }

    switch (m_ePathfindingStatus) {
    case SNIPER2_STRAFE_TRAVERSING:
        {
            SetInError(pxMovementChild->IsInError());
            SetFinished(pxMovementChild->IsInError() || pxMovementChild->IsFinished());
            break;
        }
    case SNIPER2_STRAFE_WORKING:
        {
            Asura_Navigation::NavigationFunctor::Status eStatus = pxMovementChild->GetSearchStatus();
            if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) {
                pxMovementChild->StartPathTraversal();
                m_ePathfindingStatus = SNIPER2_STRAFE_TRAVERSING;
            } else if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR) {
                SetInError(true);
                SetFinished(true);
            }
            break;
        }
    default:
        {














            ASURA_ASSERT(false, "PerFrameUpdate() - invalid state IDLE.");
            SetInError(true);
            SetFinished(true);
            break;
        }
    }
}
// match: 0x01497D00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_Behaviour_BTA_Strafe::CalculateStrafeToPosition(Sniper2_Behaviour_BTA_Strafe::StrafeDirection eDirection, Asura_Vector_3 &xTargetPosition)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(1030u)) {
        return false;
    }

    const Sniper2_BehaviourParams_BTA_Strafe &xStrafeParams = static_cast<const Sniper2_BehaviourParams_BTA_Strafe &>(xParams);

    Asura_Any_Type xAny;
    float fQueryDistance;
    float fMovementDistance;
    if (!xStrafeParams.m_xMovementDistance.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty)
        || !xAny.CopyTo<float>(fMovementDistance)) {
        return false;
    }

    if (!xStrafeParams.m_xQueryDistance.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty)
        || !xAny.CopyTo<float>(fQueryDistance)) {
        return false;
    }

    Asura_Vector_3 xOwnerPosition;
    GetProjectBrain().GetPosition(xOwnerPosition, 0x5A3E701);

    Asura_Vector_3 xDirectionFromTarget = xOwnerPosition - m_xTargetPosition;
    xDirectionFromTarget.y = 0.0f;
    xDirectionFromTarget.Normalise();

    Asura_Vector_3 xStrafeVector = xDirectionFromTarget ^ Asura_Vector_3(0.0f, -1.0f, 0.0f);
    if (eDirection == SNIPER2_STRAFE_RIGHT) {
        xStrafeVector *= -1.0f;
    } else if (eDirection == SNIPER2_STRAFE_BACK) {
        xStrafeVector = xDirectionFromTarget;
    }

    Asura_OBB xCollisionSphere(0.5f);
    Axon_PhysicsObjectData xPhysicsObjData;
    GetProjectBrain().GetPhysicsObjectData(xPhysicsObjData);
    Asura_AVector3 xStartPosition(xOwnerPosition);
    Asura_AVector3 xTestDisplacement(xStrafeVector * fQueryDistance);

    Asura_Physics_MovementQuery xQuery(
        xStartPosition,
        xTestDisplacement,
        xCollisionSphere,
        Asura_Physics_MovementQuery::ASURA_PMQCP_SPHERE,
        GetProjectBrain().GetActor().GetFlagsToIgnore(),
        true, true, true, true, true, false, 0xFFFFFFFFu,
        GetProjectBrain().GetCollisionAvoider().GetCollisionGroupsToCollideWith());
    xQuery.SetHandleToIgnore(xPhysicsObjData.m_xPhysicsObjectHandle);

    Asura_Physics_MovementQuery_Results xResults(xQuery);
    if (xResults.GetAllowedDisplacement().MagnitudeSquared() >= (fMovementDistance * fMovementDistance)) {
        Asura_Vector_3 xPotentialStrafePosition = xOwnerPosition + xStrafeVector * fMovementDistance;
        Asura_Vector_3 xModifiedPotentialPosition(xPotentialStrafePosition);
        if (Asura_AI_Navigation_System::ResolveToValidPosition(xModifiedPotentialPosition, GetProjectBrain().GetTestParams())) {
            Asura_Vector_2 xDiff(xPotentialStrafePosition.x - xModifiedPotentialPosition.x, xPotentialStrafePosition.z - xModifiedPotentialPosition.z);
            if (xDiff.MagnitudeSquared() < 0.25f) {
                xTargetPosition = xModifiedPotentialPosition;
                return true;
            }
        }
    }

    return false;
}

// match: 0x01498820
Sniper2_Behaviour_BTA_Strafe::StrafePositionScore Sniper2_Behaviour_BTA_Strafe::ScoreTargetPosition(const Asura_Vector_3 &xTestPosition)
{
    const unsigned int uTestWaypoint = Asura_AI_Navigation_System::GetNearestWaypointID(xTestPosition, GetProjectBrain().GetTestParams());
    const unsigned int uTargetWaypoint = Asura_AI_Navigation_System::GetNearestWaypointID(m_xTargetPosition, GetProjectBrain().GetTestParams());
    if (Asura_AI_Navigation_System::GetLOFData()->HasCoverFrom(uTestWaypoint, uTargetWaypoint)) {
        return SNIPER2_STRAFE_POSITION_LOFFAILED;
    }

    Asura_Vector_3 xTestLOSPosition(xTestPosition.x, xTestPosition.y - 1.0f, xTestPosition.z);
    Asura_Vector_3 xDirectionToTarget = xTestLOSPosition - m_xTargetPosition;
    const float fDistance = xDirectionToTarget.Normalise();

    Sniper2_ClientEntity_PhysicalObject::SetUseIgnoreForAIVisionFlagInLOSTest(true);

    Asura_LOS_InputData xInput(xTestLOSPosition, xDirectionToTarget, GetProjectBrain().GetOwnerGuid(), fDistance, true, 32776u);
    const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEverything(&xInput);

    Sniper2_ClientEntity_PhysicalObject::SetUseIgnoreForAIVisionFlagInLOSTest(false);

    if (pxOutput != NULL) {
        if (pxOutput->m_bHitEnvironment || (pxOutput->m_uHitEntity != ASURA_GUID_UNREGISTERED && fDistance > pxOutput->m_fDistanceToIntersection + 1.0f)) {
            return SNIPER2_STRAFE_POSITION_LOSFAILED;
        }
    }

    return SNIPER2_STRAFE_POSITION_VALID;
}

// match: 0x01498B30
Axon_Project_Brain &Sniper2_Behaviour_BTA_Strafe::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}

// match: 0x01498B80
void Sniper2_Behaviour_BTA_Strafe::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    static const char *s_aszStateStrings[3] = {
        "IDLE",
        "FINDING_ROUTE",
        "TRAVERSING_ROUTE"
    };

    Axon_Behaviour::RenderDebugInfo(xTextPos);

    Asura_Vector_3 xTargetPos(Asura_Maths::ZeroVector3);
    Asura_Any_Type xAnyType;

    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(1030u)) {
        const Sniper2_BehaviourParams_BTA_Strafe &xStrafeParams = static_cast<const Sniper2_BehaviourParams_BTA_Strafe &>(xParams);
        if (xStrafeParams.m_xTargetPosition.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty)
            && xAnyType.CopyTo<Asura_Vector_3>(xTargetPos)) {
            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s: %s ( %0.2f, %0.2f, %0.2f )", GetParams().GetName(), s_aszStateStrings[m_ePathfindingStatus], xTargetPos.x, xTargetPos.y, xTargetPos.z);
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
            return;
        }
    }

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s: %s error resolving target position", GetParams().GetName(), s_aszStateStrings[m_ePathfindingStatus]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
