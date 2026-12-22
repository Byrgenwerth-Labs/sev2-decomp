#include "Axon_Behaviour_BTA_UseCoverpoint.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_UseCoverpoint.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Core/Axon_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Locations/OrientedNode/CoverpointNode/Asura_ServerNode_Coverpoint.h"
#include "Rendering/Asura_Font_System.h"


// data: 0x01A3B080
static float dbg_fEmergeSpeed = 5.0f;


























// match: 0x01823940
Axon_Behaviour_BTA_UseCoverpoint::Axon_Behaviour_BTA_UseCoverpoint(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_USE_COVERPOINT, xBrain)
    , m_uCoverpointGuid(999u)
    , m_fInCoverDuration(0.0f)
    , m_fInEmergeDuration(0.0f)
    , m_uState(IN_COVER)
    , m_fStateTimer(0.0f)
    , m_uEmergePointIndex(0u)
{
}

// match: 0x01823AD0
bool Axon_Behaviour_BTA_UseCoverpoint::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_USE_COVERPOINT) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x01823B50
void Axon_Behaviour_BTA_UseCoverpoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_UseCoverpoint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    if (uVersion == 0u) {
        xStream >> m_uCoverpointGuid;
        xStream >> m_fInCoverDuration;
        xStream >> m_fInEmergeDuration;
        xStream >> m_uState;
        xStream >> m_fStateTimer;
        xStream >> m_uEmergePointIndex;
    }
}

// match: 0x01823CF0
void Axon_Behaviour_BTA_UseCoverpoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);

    xStream << m_uCoverpointGuid;
    xStream << m_fInCoverDuration;
    xStream << m_fInEmergeDuration;
    xStream << m_uState;
    xStream << m_fStateTimer;
    xStream << m_uEmergePointIndex;
}

// match: 0x01823DD0
void Axon_Behaviour_BTA_UseCoverpoint::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    static const char *s_aszStateStrings[NUM_STATES] = {
        "IN_COVER",
        "CHOOSE_EMERGE",
        "MOVING_TO_EMERGE",
        "IN_EMERGE",
        "POPPED_UP",
        "MOVING_TO_COVER"
    };

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s: %u, %s, %.1f", GetParams().GetName(), m_uCoverpointGuid, s_aszStateStrings[m_uState], m_fStateTimer);

    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}


































// match: 0x01823EF0
bool Axon_Behaviour_BTA_UseCoverpoint::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    if (!InitialiseFromParams()) {
        return false;
    }

    SwitchToState(IN_COVER);

    return true;
}

// match: 0x01823FA0
void Axon_Behaviour_BTA_UseCoverpoint::Deactivate()
{
    GetBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::SetParams(false, 5u));
    m_uState = IN_COVER;
    Axon_Behaviour::Deactivate();
}

// match: 0x01824050
void Axon_Behaviour_BTA_UseCoverpoint::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    const Asura_ServerNode_Coverpoint *pxCoverpoint = Asura_ServerNode_Coverpoint::FindEntity(m_uCoverpointGuid);
    if (pxCoverpoint == NULL) {
        SetFinished(true);
    }

    if (IsFinished()) {
        return;
    }

    switch (m_uState) {
    case IN_COVER:
        m_fStateTimer -= fTimeslice;
        if (m_fStateTimer < 0.0f) {
            SwitchToState(CHOOSE_EMERGE);
        }
        break;

    case CHOOSE_EMERGE:
        SetFinished(true);
        break;

    case MOVING_TO_EMERGE: {
        m_fStateTimer += fTimeslice;

        const Asura_Vector_3 &xDestination = pxCoverpoint->GetEmergePointPosition(m_uEmergePointIndex);
        Asura_Vector_3 xOurPosition;
        GetBrain().GetPosition(xOurPosition, 0u);
        Asura_Vector_3 xToDestination = xDestination - xOurPosition;

        if (m_fStateTimer > 2.0f) {
            SwitchToState(IN_EMERGE);
        } else if (xToDestination.MagnitudeSquared() < 0.01f) {
            SwitchToState(IN_EMERGE);
        } else {
            xToDestination.Normalise();
            GetBrain().SetVelocity(xToDestination * dbg_fEmergeSpeed, Axon_Brain::SetParams(false, 5u));
        }
        break;
    }

    case IN_EMERGE:
        m_fStateTimer -= fTimeslice;
        if (m_fStateTimer < 0.0f) {
            SwitchToState(MOVING_TO_COVER);
        }
        break;

    case POPPED_UP:
        m_fStateTimer -= fTimeslice;
        if (m_fStateTimer < 0.0f) {
            SwitchToState(IN_COVER);
        }
        break;

    case MOVING_TO_COVER: {
        const Asura_Vector_3 &xDestination = pxCoverpoint->GetPosition();
        Asura_Vector_3 xOurPosition;
        GetBrain().GetPosition(xOurPosition, 0u);
        Asura_Vector_3 xToDestination = xDestination - xOurPosition;

        if (m_fStateTimer > 2.0f) {
            SwitchToState(IN_COVER);
        } else if (xToDestination.MagnitudeSquared() < 0.01f) {
            SwitchToState(IN_COVER);
        } else {
            xToDestination.Normalise();
            GetBrain().SetVelocity(xToDestination * dbg_fEmergeSpeed, Axon_Brain::SetParams(false, 5u));
        }
        break;
    }

    default:
        SetFinished(true);
        break;
    }
}
// match: 0x01824670
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Axon_Behaviour_BTA_UseCoverpoint::InitialiseFromParams()
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_USE_COVERPOINT)) {
        return false;
    }

    const Axon_BehaviourParams_BTA_UseCoverpoint &xUCParams = static_cast<const Axon_BehaviourParams_BTA_UseCoverpoint &>(xParams);

    Asura_Any_Type xAnyType;
    Asura_GuidAndUserData xGnT;
    if (xUCParams.m_xCoverpoint.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_GuidAndUserData>(xGnT)) {
        m_uCoverpointGuid = xGnT.m_uGuid;
    } else {
        return false;
    }

    float fDuration;
    if (xUCParams.m_xInCoverDuration.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(fDuration)) {
        m_fInCoverDuration = fDuration;
    } else {
        return false;
    }

    if (xUCParams.m_xInEmergeDuration.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(fDuration)) {
        m_fInEmergeDuration = fDuration;
    } else {
        return false;
    }

    return true;
}

// match: 0x018248F0
void Axon_Behaviour_BTA_UseCoverpoint::SwitchToState(const unsigned int uNextState)
{
    switch (m_uState) {
    case MOVING_TO_EMERGE:
    case MOVING_TO_COVER:
        GetBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::SetParams(false, 5u));
        break;
    default:
        break;
    }

    m_uState = uNextState;

    switch (m_uState) {
    case IN_COVER:
        m_fStateTimer = Asura_Random::GetFloat(m_fInCoverDuration * 0.75f, m_fInCoverDuration * 1.25f);
        break;

    case CHOOSE_EMERGE: {
        const Asura_ServerNode_Coverpoint *pxCoverpoint = Asura_ServerNode_Coverpoint::FindEntity(m_uCoverpointGuid);
        if (pxCoverpoint == NULL) {
            SetFinished(true);
            break;
        }

        const unsigned int uNumEmergePoints = pxCoverpoint->GetEmergePointCount();
        if (uNumEmergePoints > 0u) {
            const unsigned int uRandomPoint = Asura_Random::GetIntU(0u, pxCoverpoint->GetIsLowCover() ? uNumEmergePoints : (uNumEmergePoints - 1));
            if (uRandomPoint == uNumEmergePoints) {
                SwitchToState(POPPED_UP);
            } else {
                m_uEmergePointIndex = uRandomPoint;
                SwitchToState(MOVING_TO_EMERGE);
            }
        } else if (pxCoverpoint->GetIsLowCover()) {
            SwitchToState(POPPED_UP);
        } else {
            SetFinished(true);
        }
        break;
    }

    case MOVING_TO_EMERGE:
        m_fStateTimer = 0.0f;
        break;

    case IN_EMERGE:
        m_fStateTimer = Asura_Random::GetFloat(m_fInEmergeDuration * 0.75f, m_fInEmergeDuration * 1.25f);
        break;

    case POPPED_UP:
        m_fStateTimer = Asura_Random::GetFloat(m_fInEmergeDuration * 0.75f, m_fInEmergeDuration * 1.25f);
        break;

    case MOVING_TO_COVER:
        m_fStateTimer = 0.0f;
        break;

    default:
        SetFinished(true);
        break;
    }
}
