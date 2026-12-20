#include "Axon_Behaviour_BTA_MoveAwayFrom.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_MoveAwayFrom.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Core/Axon_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"

// data: 0x01A3B01C
static float dbg_fMaxRangeThreshold = 1.0f;
// data: 0x01A3B020
static float dbg_fRacalcPathDistance = 10.0f;

































// match: 0x0181B570
Axon_Behaviour_BTA_MoveAwayFrom::Axon_Behaviour_BTA_MoveAwayFrom(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_MOVE_AWAY_FROM, xBrain)
    , m_fMaximumRangeSq(100.0f)
    , m_pxMovementChild(NULL)
    , m_xPathfindBasePos(Asura_Maths::ZeroVector3)
    , m_iState(INITIAL)
{
    SetRequestUpdateOnFinish(true);
}
// match: 0x0181B6F0
bool Axon_Behaviour_BTA_MoveAwayFrom::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_MOVE_AWAY_FROM) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0181B770
void Axon_Behaviour_BTA_MoveAwayFrom::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_MoveAwayFrom::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1u || uVersion == 0u) {
        xStream >> m_fMaximumRangeSq;
        xStream >> m_xPathfindBasePos;
    }
    if (uVersion == 0u) {
        SetRequestUpdateOnFinish(true);
    }
}



// match: 0x0181B8E0
void Axon_Behaviour_BTA_MoveAwayFrom::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_fMaximumRangeSq;
    xStream << m_xPathfindBasePos;
}






















// match: 0x0181B970
// stop: relocation CRC 0x64282EB6 vs 0xBAD9C846 (data CRC and all instructions/referents identical; $LN label numbering)
bool Axon_Behaviour_BTA_MoveAwayFrom::Activate()
{
    bool bOk = Axon_Behaviour::Activate();
    m_iState = INITIAL;
    m_pxMovementChild = static_cast<Axon_Behaviour_Movement *>(CreateChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, NULL, true));
    if (m_pxMovementChild == NULL) {
        bOk = false;
    }
    if (bOk) {
        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTA_MOVE_AWAY_FROM)) {
            float fMaxRange;
            Asura_Any_Type xAnyType;
            const Axon_BehaviourParams_BTA_MoveAwayFrom &xMAFParams = static_cast<const Axon_BehaviourParams_BTA_MoveAwayFrom &>(xParams);

            if (xMAFParams.m_xMaximumRange.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(fMaxRange)) {
                m_fMaximumRangeSq = fMaxRange * fMaxRange;
            } else {
                bOk = false;
            }

            if (xMAFParams.m_xSource.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(m_xPathfindBasePos)) { // RULE-EXCEPTION: R17, target emits jmp-over-else from empty if-branch
            } else {
                bOk = false;
            }
        } else {
            bOk = false;
        }

        if (bOk) {
            if (!RePathfind(m_xPathfindBasePos)) {
                bOk = false;
            }
        }
    }

    if (bOk) {
        bOk = UpdatePathFinding(false);
    }

    if (!bOk) {
        SetInError(true);
        SetFinished(true);
    }
    return bOk;
}
















// match: 0x0181BBE0
void Axon_Behaviour_BTA_MoveAwayFrom::Deactivate()
{
    DestroyChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, true, false);
    m_pxMovementChild = NULL;
    m_xPathfindBasePos = Asura_Maths::ZeroVector3;
    m_iState = INITIAL;
    Axon_Behaviour::Deactivate();
}


// match: 0x0181BC70
void Axon_Behaviour_BTA_MoveAwayFrom::PostLoadInitialise()
{
    Axon_Behaviour::PostLoadInitialise();
    m_iState = INITIAL;
    m_pxMovementChild = static_cast<Axon_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_MOVEMENT, false));
}






// match: 0x0181BCF0
void Axon_Behaviour_BTA_MoveAwayFrom::Update(const float fTimeSlice)
{
    Axon_Behaviour::Update(fTimeSlice);
    UpdatePathFinding(false);
}

// match: 0x0181BD60
void Axon_Behaviour_BTA_MoveAwayFrom::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);
    ASURA_ASSERT(m_pxMovementChild, "Child behaviour disappeared, this is bad!\n");

    if (CheckRange()) {
        m_pxMovementChild->StopPathTraversal();
        SetFinished(true);
        return;
    }

    switch (m_iState) {
    default:
        UpdatePathFinding(true);
        break;
    case FINDING_ROUTE:
        {
            Asura_Navigation::NavigationFunctor::Status eStatus = m_pxMovementChild->GetSearchStatus();
            if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) {
                m_pxMovementChild->StartPathTraversal();
                m_iState = TRAVERSING_ROUTE;
            } else if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR) {
                SetInError(true);
                SetFinished(true);
            }
        }
        break;
    case TRAVERSING_ROUTE:
        SetInError(m_pxMovementChild->IsInError());
        SetFinished(m_pxMovementChild->IsInError() || m_pxMovementChild->IsFinished());
        break;
    }
}
















// match: 0x0181BFB0
bool Axon_Behaviour_BTA_MoveAwayFrom::UpdatePathFinding(bool bForceRepathfind)
{
    bool bOk = true;
    Asura_Vector_3 xNewBasePos(Asura_Maths::ZeroVector3);
    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTA_MOVE_AWAY_FROM)) {
        Asura_Any_Type xAnyType;
        const Axon_BehaviourParams_BTA_MoveAwayFrom &xMAFParams = static_cast<const Axon_BehaviourParams_BTA_MoveAwayFrom &>(xParams);

        if (xMAFParams.m_xSource.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(xNewBasePos)) { // RULE-EXCEPTION: R17, target emits jmp-over-else from empty if-branch
        } else {
            bOk = false;
        }
        if (bOk) {
            Asura_Vector_3 xTempVec = xNewBasePos - m_xPathfindBasePos;
            float fDifferenceDist = xTempVec.Normalise();
            if (fDifferenceDist > dbg_fRacalcPathDistance || bForceRepathfind) {
                bOk &= RePathfind(xNewBasePos);
            }
        }
    }
    if (!bOk) {
        SetInError(true);
        SetFinished(true);
    }
    return bOk;
}











// match: 0x0181C260
bool Axon_Behaviour_BTA_MoveAwayFrom::CheckRange()
{
    ASURA_ASSERT(m_pxMovementChild, "Child behaviour disappeared, this is bad!\n");
    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);
    const float fDistanceSq = (m_xPathfindBasePos - xOwnerPosition).MagnitudeSquared();
    if (fDistanceSq > m_fMaximumRangeSq - dbg_fMaxRangeThreshold) {
        return true;
    } else if (m_pxMovementChild->IsFinished() || m_pxMovementChild->IsInError()) {
        UpdatePathFinding(true);
        return IsInError() || IsFinished();
    }
    return false;
}







// match: 0x0181C470
bool Axon_Behaviour_BTA_MoveAwayFrom::RePathfind(const Asura_Vector_3 &xNewPosition)
{
    ASURA_ASSERT(m_pxMovementChild, "Child behaviour disappeared, this is bad!\n");
    m_xPathfindBasePos = xNewPosition;
    float fMaximumRange = Asura_Maths::Sqrt(m_fMaximumRangeSq);
    Asura_Navigation::NavigationFunctor::Status eStatus = m_pxMovementChild->AsynchFindPathAwayFrom(m_xPathfindBasePos, fMaximumRange);
    if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) {
        if (CheckRange()) {
            m_iState = INITIAL;
            SetFinished(true);
            return true;
        } else {
            m_pxMovementChild->StartPathTraversal();
            m_iState = TRAVERSING_ROUTE;
            return true;
        }
    } else if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {
        m_iState = FINDING_ROUTE;
        return true;
    } else {
        SetInError(true);
        SetFinished(true);
    }
    return false;
}










// match: 0x0181C630
void Axon_Behaviour_BTA_MoveAwayFrom::SetMaximumRange(float fMaxRange)
{
    float fTempRangeSqrd = fMaxRange * fMaxRange;
    if (m_fMaximumRangeSq != fTempRangeSqrd) {
        m_fMaximumRangeSq = fTempRangeSqrd;
        RePathfind(m_xPathfindBasePos);
    }
}





// match: 0x0181C6D0
void Axon_Behaviour_BTA_MoveAwayFrom::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    static const char *s_aszStateStrings[3] = {
        "INITIAL",
        "FINDING_ROUTE",
        "TRAVERSING_ROUTE"
    };
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "A: %s: %s %0.2f %0.2f %0.2f", GetParams().GetName(), s_aszStateStrings[m_iState], m_xPathfindBasePos.x, m_xPathfindBasePos.y, m_xPathfindBasePos.z);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
