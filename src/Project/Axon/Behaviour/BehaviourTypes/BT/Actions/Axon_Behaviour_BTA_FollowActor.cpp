#include "Axon_Behaviour_BTA_FollowActor.h"
#include "AI/Asura_AI_Navigation.h"
#include "AI/Asura_Nav_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_FollowActor.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Axon_Brain.h"
#include "Entity/Asura_Entity.h"
#include "Rendering/Asura_Font_System.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"
// data: 0x01A14BB4
static const float s_fStandStillPeriodMin = 5.0f;
// data: 0x01A14BB8
static const float s_fStandStillPeriodMax = 15.0f;
// data: 0x01A3AFF0
static const char *s_aszStateStrings[5] = {
    "WAITING",
    "INTO_MOVING_TOWARDS",
    "MOVING_TOWARDS",
    "MOVING_AWAY",
    "MOVING_AROUND",
};


















// match: 0x01816C10
Axon_Behaviour_BTA_FollowActor::Axon_Behaviour_BTA_FollowActor(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_FOLLOW_ACTOR, xBrain)
    , m_uGuidToFollow(999u)
    , m_fInnerRadiusSq(0.0f)
    , m_fOuterRadiusSq(0.0f)
    , m_fIdealDistance(0.0f)
    , m_fIdealDelta(0.0f)
    , m_iState(WAITING)
    , m_fTimer(0.0f)
    , m_pxMovementChild(NULL)
    , m_eRange(RANGE_IDEAL)
    , m_xPathfindBasePos(Asura_Maths::ZeroVector3)
{
}
// match: 0x01816DF0
bool Axon_Behaviour_BTA_FollowActor::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_FOLLOW_ACTOR) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01816E70
void Axon_Behaviour_BTA_FollowActor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_FollowActor::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2) {
        xStream >> m_uGuidToFollow;
        xStream >> m_fInnerRadiusSq;
        xStream >> m_fOuterRadiusSq;
        xStream >> m_fIdealDistance;
        xStream >> m_fTimer;
    } else if (uVersion == 1) {
        Axon_MetaValue xMetaValue;
        xMetaValue.ReadFromChunkStream(xStream);
        xMetaValue.ReadFromChunkStream(xStream);
        xMetaValue.ReadFromChunkStream(xStream);
        xStream >> m_fInnerRadiusSq;
        xStream >> m_fOuterRadiusSq;
        xStream >> m_fIdealDistance;
        xStream >> m_fTimer;
        xStream >> m_uGuidToFollow;
    } else if (uVersion == 0) {
        xStream >> m_fInnerRadiusSq;
        xStream >> m_fOuterRadiusSq;
        xStream >> m_fIdealDistance;
        xStream >> m_fTimer;
        xStream >> m_uGuidToFollow;
    }
}






// match: 0x01817140
void Axon_Behaviour_BTA_FollowActor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_uGuidToFollow;
    xStream << m_fInnerRadiusSq;
    xStream << m_fOuterRadiusSq;
    xStream << m_fIdealDistance;
    xStream << m_fTimer;
}














































// match: 0x01817210
void Axon_Behaviour_BTA_FollowActor::SetGuidToFollow(const unsigned int uTargetActorGuid)
{
    m_uGuidToFollow = uTargetActorGuid;
    OnNewTargetActor();
}
// match: 0x01817280
void Axon_Behaviour_BTA_FollowActor::SetRadii(float fInnerRadius, float fOuterRadius)
{
    ASURA_ASSERT(fInnerRadius <= fOuterRadius, "Axon_Behaviour_BTA_FollowActor::SetRadii - bad radii values");
    m_fInnerRadiusSq = fInnerRadius * fInnerRadius;
    m_fOuterRadiusSq = fOuterRadius * fOuterRadius;
    const float fRange = fOuterRadius - fInnerRadius;
    m_fIdealDistance = fInnerRadius + Asura_Random::GetFloat(0.3f, 0.7f) * fRange;
    m_fIdealDelta = fRange * 0.1f;
}

// match: 0x018173C0
bool Axon_Behaviour_BTA_FollowActor::Activate()
{
    if (!PARENT::Activate()) {
        return false;
    }

    bool bOk = true;
    const Axon_BehaviourParams &xParams = GetParams();
    const Axon_BehaviourParams_BTA_FollowActor *pxFAParams = NULL;
    if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_FOLLOW_ACTOR)) {
        pxFAParams = static_cast<const Axon_BehaviourParams_BTA_FollowActor *>(&xParams);
    }

    if (m_uGuidToFollow == 999u) {
        if (pxFAParams != NULL) {
            Asura_Any_Type xAnyType;
            Asura_GuidAndUserData xGuidAndType;
            if (pxFAParams->m_xObjectToFollow.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo(xGuidAndType)) {
                SetGuidToFollow(xGuidAndType.m_uGuid);
            } else {
                bOk = false;
            }
        } else {
            bOk = false;
        }
    }

    float fInnerRadius = 5.0f;
    float fOuterRadius = 10.0f;

    if (pxFAParams != NULL) {
        Asura_Any_Type xAnyType;
        if (pxFAParams->m_xInnerRadius.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo(fInnerRadius)) { // RULE-EXCEPTION: R17, empty if before else emits 2-byte jmp
        } else {
            bOk = false;
        }
    }

    if (pxFAParams != NULL) {
        Asura_Any_Type xAnyType;
        if (pxFAParams->m_xOuterRadius.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo(fOuterRadius)) { // RULE-EXCEPTION: R17, empty if before else emits 2-byte jmp
        } else {
            bOk = false;
        }
    }

    SetRadii(fInnerRadius, fOuterRadius);

    m_pxMovementChild = static_cast<Axon_Behaviour_Movement *>(CreateChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, NULL, true));
    if (m_pxMovementChild == NULL) {
        bOk = false;
    }

    if (bOk) {
        bOk = FindInitialPath();
    }

    if (!bOk) {
        SetInError(true);
        SetFinished(true);
    }

    return bOk;
}













































// match: 0x01817750
void Axon_Behaviour_BTA_FollowActor::Deactivate()
{
    DestroyChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, true, false);
    PARENT::Deactivate();
    m_iState = WAITING;
    m_pxMovementChild = NULL;
    m_uGuidToFollow = 999u;
}


// match: 0x018177E0
void Axon_Behaviour_BTA_FollowActor::PostLoadInitialise()
{
    PARENT::PostLoadInitialise();
    m_pxMovementChild = static_cast<Axon_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_MOVEMENT, false));
}
// match: 0x01817850
void Axon_Behaviour_BTA_FollowActor::PerFrameUpdate(const float fTimeslice)
{
    PARENT::PerFrameUpdate(fTimeslice);

    Asura_Vector_3 xFollowObjectPosition;
    if (!GetTargetFollowPosition(xFollowObjectPosition)) {
        SetInError(true);
        SetFinished(true);
        return;
    }

    UpdateRadii();
    Range eRange = UpdateRange(xFollowObjectPosition);

    switch (m_iState) {
    case WAITING:
        {
            m_fTimer -= fTimeslice;
            if (eRange == RANGE_TOO_NEAR) {
                SwitchToState(MOVING_AWAY);
            } else if (eRange == RANGE_TOO_FAR) {
                SwitchToState(INTO_MOVING_TOWARDS);
            } else if (m_fTimer <= 0.0f) {
                SwitchToState(MOVING_AROUND);
            } else {
                Asura_Vector_3 xLookAtPosition;
                GetTargetLookAtPosition(xLookAtPosition);
                GetBrain().SetLookPosition(xLookAtPosition, Axon_Brain::SetParams(false, 6));
            }
        }
        break;
    case INTO_MOVING_TOWARDS:
        {
            Asura_Navigation::NavigationFunctor::Status eStatus = m_pxMovementChild->GetSearchStatus();
            if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) {
                SwitchToState(MOVING_TOWARDS);
            } else if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR) {
                SetInError(true);
                SetFinished(true);
            }
            break;
        }
    case MOVING_TOWARDS:
        {
            m_fTimer += fTimeslice;
            const bool bCanTerminateMovement = m_pxMovementChild->DoCanBeTerminated();
            const bool bMovementFinished = m_pxMovementChild->IsFinished();
            const bool bMovementInError = m_pxMovementChild->IsInError();

            if (bMovementInError) {
                SetInError(true);
                SetFinished(true);
            } else if (bCanTerminateMovement && (eRange == RANGE_IDEAL || bMovementFinished)) {
                SwitchToState(WAITING);
            } else if (bCanTerminateMovement && eRange == RANGE_TOO_NEAR) {
                SwitchToState(MOVING_AWAY);
            } else if (bCanTerminateMovement && m_fTimer > 1.0f && !xFollowObjectPosition.ApproximatelyEquals(m_xPathfindBasePos, 1.0f)) {
                SwitchToState(INTO_MOVING_TOWARDS);
            } else {
                const float fPathLength = m_pxMovementChild->GetPathRemainingLength();
                const float fSpeed = Asura_Maths::ClampToRange(fPathLength * 0.1f, 0.25f, 1.0f);
                m_pxMovementChild->SetSpeed(fSpeed);
            }
            break;
        }
    case MOVING_AWAY:
        {
            m_fTimer += fTimeslice;
            const bool bCanTerminateMovement = m_pxMovementChild->DoCanBeTerminated();
            const bool bMovementFinished = m_pxMovementChild->IsFinished();
            const bool bMovementInError = m_pxMovementChild->IsInError();

            if (bMovementInError) {
                SetInError(true);
                SetFinished(true);
            } else if (bCanTerminateMovement && (eRange == RANGE_IDEAL || bMovementFinished)) {
                SwitchToState(WAITING);
            } else if (bCanTerminateMovement && eRange == RANGE_TOO_FAR) {
                SwitchToState(INTO_MOVING_TOWARDS);
            } else if (bCanTerminateMovement && m_fTimer > 1.0f && !xFollowObjectPosition.ApproximatelyEquals(m_xPathfindBasePos, 1.0f)) {
                SwitchToState(MOVING_AWAY);
            } else {
                const float fPathLength = m_pxMovementChild->GetPathRemainingLength();
                const float fSpeed = Asura_Maths::ClampToRange(fPathLength * 0.1f, 0.25f, 1.0f);
                m_pxMovementChild->SetSpeed(fSpeed);
            }
            break;
        }
    case MOVING_AROUND:
        {
            const bool bCanTerminateMovement = m_pxMovementChild->DoCanBeTerminated();
            const bool bMovementFinished = m_pxMovementChild->IsFinished();
            const bool bMovementInError = m_pxMovementChild->IsInError();

            if (bCanTerminateMovement && eRange == RANGE_TOO_NEAR) {
                SwitchToState(MOVING_AWAY);
            } else if (bCanTerminateMovement && eRange == RANGE_TOO_FAR) {
                SwitchToState(INTO_MOVING_TOWARDS);
            } else if (bMovementInError) {
                SetInError(true);
                SetFinished(true);
            } else if (bMovementFinished) {
                SwitchToState(WAITING);
            }
            break;
        }
    default:
        m_uGuidToFollow = 999u;
        break;
    }
}




















































// match: 0x01818190
void Axon_Behaviour_BTA_FollowActor::OnNewTargetActor()
{
    SwitchToState(WAITING);
}
// match: 0x01818200
bool Axon_Behaviour_BTA_FollowActor::FindInitialPath()
{
    Asura_Vector_3 xFollowObjectPosition;
    if (!GetTargetFollowPosition(xFollowObjectPosition)) {
        return false;
    }

    Range eRange = UpdateRange(xFollowObjectPosition);
    if (eRange == RANGE_TOO_NEAR) {
        SwitchToState(MOVING_AWAY);
    } else if (eRange == RANGE_TOO_FAR) {
        SwitchToState(INTO_MOVING_TOWARDS);
    } else {
        SwitchToState(MOVING_AROUND);
    }

    return true;
}





// match: 0x01818340
void Axon_Behaviour_BTA_FollowActor::SwitchToState(int iNextState)
{
    switch (m_iState) {
    case MOVING_TOWARDS:
    case MOVING_AWAY:
    case MOVING_AROUND:
        m_pxMovementChild->StopPathTraversal();
        break;
    default:
        break;
    }

    m_iState = iNextState;
    m_fTimer = 0.0f;

    switch (m_iState) {
    case INTO_MOVING_TOWARDS:
        {
            GetTargetFollowPosition(m_xPathfindBasePos);
            Asura_Navigation::NavigationFunctor::Status eStatus = m_pxMovementChild->AsynchFindPathTo(m_xPathfindBasePos);
            if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) {
                SwitchToState(MOVING_TOWARDS);
            } else if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR) {
                SetInError(true);
                SetFinished(true);
            }
            break;
        }
    case MOVING_TOWARDS:
        {
            const float fPathLength = m_pxMovementChild->GetPathRemainingLength();
            const float fSpeed = Asura_Maths::ClampToRange(fPathLength * 0.1f, 0.25f, 1.0f);
            m_pxMovementChild->SetSpeed(fSpeed);
            m_pxMovementChild->StartPathTraversal();
            break;
        }
    case MOVING_AWAY:
        {
            GetTargetFollowPosition(m_xPathfindBasePos);
            if (m_pxMovementChild->FindPathAwayFrom(m_xPathfindBasePos, m_fIdealDistance)) {
                const float fPathLength = m_pxMovementChild->GetPathRemainingLength();
                const float fSpeed = Asura_Maths::ClampToRange(fPathLength * 0.1f, 0.25f, 1.0f);
                m_pxMovementChild->SetSpeed(fSpeed);
                m_pxMovementChild->StartPathTraversal();
            } else {
                SetInError(true);
                SetFinished(true);
            }
        }
        break;
    case MOVING_AROUND:
        {
            Asura_Vector_3 xFollowObjectPosition;
            GetTargetFollowPosition(xFollowObjectPosition);

            Asura_Vector_3 xRandomDirection(Asura_Random::GetFloat(-1.0f, 1.0f), 0.0f, Asura_Random::GetFloat(-1.0f, 1.0f));
            xRandomDirection.Normalise();

            Asura_Navigation::InDirectionToIdealFunctor *pxIDTIFunctor = static_cast<Asura_Navigation::InDirectionToIdealFunctor *>(GetBrain().CreateNavigationFunctor(102));
            pxIDTIFunctor->SetTestParams(GetBrain().GetTestParams());
            pxIDTIFunctor->SetAPParams(GetBrain().GetAPParams());
            pxIDTIFunctor->SetStartPosition(xFollowObjectPosition);
            pxIDTIFunctor->SetRange(m_fIdealDistance * 1.5f);
            pxIDTIFunctor->SetDirection(xRandomDirection);
            pxIDTIFunctor->SetIdealDistance(m_fIdealDistance);
            pxIDTIFunctor->Search();

            if (pxIDTIFunctor->GetBestWPID() == 65535u) {
                SwitchToState(WAITING);
            } else {
                const Asura_AI_NavVertex *pxToWP = Asura_AI_Navigation_System::GetWaypoint(pxIDTIFunctor->GetBestWPID());
                Asura_Navigation::FromToWithRangePathFindFunctor *pxFTWRFunctor = static_cast<Asura_Navigation::FromToWithRangePathFindFunctor *>(GetBrain().CreateNavigationFunctor(12));
                pxFTWRFunctor->SetTestParams(GetBrain().GetTestParams());
                pxFTWRFunctor->SetAPParams(GetBrain().GetAPParams());
                Asura_Vector_3 xOwnerPosition;
                GetBrain().GetPosition(xOwnerPosition, 0);
                pxFTWRFunctor->SetFromToPos(xOwnerPosition, pxToWP->GetPosition());
                pxFTWRFunctor->SetBasePos(xFollowObjectPosition);
                pxFTWRFunctor->SetIdealRange(m_fIdealDistance);

                if (m_pxMovementChild->FindPath(*pxFTWRFunctor, NULL)) {
                    m_pxMovementChild->SetSpeed(0.25f);
                    m_pxMovementChild->StartPathTraversal();
                } else {
                    SwitchToState(WAITING);
                }

                GetBrain().DestroyNavigationFunctor(pxFTWRFunctor);
            }

            GetBrain().DestroyNavigationFunctor(pxIDTIFunctor);
            break;
        }
    case WAITING:
        m_fTimer = Asura_Random::GetFloat(s_fStandStillPeriodMin, s_fStandStillPeriodMax);
        break;
    default:
        break;
    }
}






































// match: 0x01818F10
bool Axon_Behaviour_BTA_FollowActor::GetTargetFollowPosition(Asura_Vector_3 &xPosition)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_FOLLOW_ACTOR)) {
        xPosition = Asura_Maths::ZeroVector3;
        return false;
    }

    const Axon_BehaviourParams_BTA_FollowActor &xFAParams = static_cast<const Axon_BehaviourParams_BTA_FollowActor &>(xParams);
    Asura_Any_Type xValue;
    Asura_GuidAndUserData xGuidToFollow;
    if (!xFAParams.m_xObjectToFollow.ResolveToValue(*this, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo(xGuidToFollow)) {
        xPosition = Asura_Maths::ZeroVector3;
        return false;
    }

    m_uGuidToFollow = xGuidToFollow.m_uGuid;
    const Asura_Entity_Server *pxServerEntity = Asura_Entity_Server::FindEntity(m_uGuidToFollow, true);
    if (pxServerEntity != NULL) {
        Asura_Any_Type xAnyType;
        return pxServerEntity->GetProperty(0x2A6AF24, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo(xPosition);
    } else {
        xPosition = Asura_Maths::ZeroVector3;
        return false;
    }
}

// match: 0x018191C0
void Axon_Behaviour_BTA_FollowActor::GetTargetLookAtPosition(Asura_Vector_3 &xPosition)
{
    GetTargetFollowPosition(xPosition);
    xPosition.y -= 1.5f;
}
// match: 0x01819240
void Axon_Behaviour_BTA_FollowActor::UpdateRadii()
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_FOLLOW_ACTOR)) {
        const Axon_BehaviourParams_BTA_FollowActor &xFAParams = static_cast<const Axon_BehaviourParams_BTA_FollowActor &>(xParams);
        Asura_Any_Type xAnyType;
        float fInnerRadius;
        float fOuterRadius;
        if (xFAParams.m_xInnerRadius.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) &&
            xAnyType.CopyTo(fInnerRadius) &&
            xFAParams.m_xOuterRadius.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) &&
            xAnyType.CopyTo(fOuterRadius)) {
            SetRadii(fInnerRadius, fOuterRadius);
        }
    }
}
// match: 0x01819400
Axon_Behaviour_BTA_FollowActor::Range Axon_Behaviour_BTA_FollowActor::UpdateRange(const Asura_Vector_3 &xFollowObjectPosition)
{
    float fDistanceSq;
    if (m_iState == MOVING_TOWARDS) {
        fDistanceSq = m_pxMovementChild->GetPathRemainingLength();
        fDistanceSq *= fDistanceSq;
    } else {
        Asura_Vector_3 xOwnerPosition;
        GetBrain().GetPosition(xOwnerPosition, 0);
        fDistanceSq = (xFollowObjectPosition - xOwnerPosition).MagnitudeSquared();
    }

    const float fIdealInnerDistanceSq = (m_fIdealDistance - m_fIdealDelta) * (m_fIdealDistance - m_fIdealDelta);
    const float fIdealOuterDistanceSq = (m_fIdealDistance + m_fIdealDelta) * (m_fIdealDistance + m_fIdealDelta);

    if (fDistanceSq < m_fInnerRadiusSq) {
        m_eRange = RANGE_TOO_NEAR;
    } else if (fDistanceSq < fIdealInnerDistanceSq) {
        m_eRange = RANGE_NEAR;
    } else if (fDistanceSq < fIdealOuterDistanceSq) {
        m_eRange = RANGE_IDEAL;
    } else if (fDistanceSq < m_fOuterRadiusSq) {
        m_eRange = RANGE_FAR;
    } else {
        m_eRange = RANGE_TOO_FAR;
    }

    return m_eRange;
}











// match: 0x01819620
void Axon_Behaviour_BTA_FollowActor::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "A: %s: %u, %0.2f, %0.2f, %s", GetParams().GetName(), m_uGuidToFollow, Asura_Maths::Sqrt(m_fInnerRadiusSq), Asura_Maths::Sqrt(m_fOuterRadiusSq), s_aszStateStrings[m_iState]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
