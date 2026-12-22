#include "Axon_Behaviour_BTA_UseGuardZone.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_UseGuardZone.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Locations/GuardZone/Asura_ServerNode_GuardZone.h"
#include "Entity/Locations/OrientedNode/Asura_ServerNode_OrientedNode.h"
#include "Network/Asura_Guid.h"
#include "Rendering/Asura_Font_System.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"

// data: 0x01A3B0AC
static const char *s_aszStateStrings[4] = {
    "WAITING_FOR_GUARD_ZONE",
    "WAITING_FOR_GUARD_POINT",
    "WAITING_AT_GUARD_POINT",
    "MOVING_TO_GUARD_POINT"
};
















// match: 0x01825970
// Axon_Behaviour_BTA_UseGuardZone::Axon_Behaviour_BTA_UseGuardZone
Axon_Behaviour_BTA_UseGuardZone::Axon_Behaviour_BTA_UseGuardZone(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_USE_GUARD_ZONE, xBrain)
    , m_uGuardZoneGuid(999u)
    , m_uGuardPointGuid(999u)
    , m_iState(WAITING_FOR_GUARD_ZONE)
    , m_fWaitTimer(0.0f)
{
}

// match: 0x01825AE0
// Axon_Behaviour_BTA_UseGuardZone::IsBaseOrDerivativeOf
bool Axon_Behaviour_BTA_UseGuardZone::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_USE_GUARD_ZONE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01825B60
// Axon_Behaviour_BTA_UseGuardZone::ReadFromChunkStream
void Axon_Behaviour_BTA_UseGuardZone::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_UseGuardZone::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2u) {
        xStream >> m_iState;
        xStream >> m_uGuardZoneGuid;
        xStream >> m_uGuardPointGuid;
        xStream >> m_fWaitTimer;
    } else if (uVersion == 1u) {
        Axon_MetaValue xMetaValue;
        xMetaValue.ReadFromChunkStream(xStream);
        xStream >> m_iState;
        xStream >> m_uGuardZoneGuid;
        xStream >> m_uGuardPointGuid;
    } else if (uVersion == 0u) {
        xStream >> m_iState;
        xStream >> m_uGuardZoneGuid;
        xStream >> m_uGuardPointGuid;
    }
}

// match: 0x01825DB0
// Axon_Behaviour_BTA_UseGuardZone::WriteToChunkStream
void Axon_Behaviour_BTA_UseGuardZone::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_iState;
    xStream << m_uGuardZoneGuid;
    xStream << m_uGuardPointGuid;
    xStream << m_fWaitTimer;
}

// match: 0x01825E70
// Axon_Behaviour_BTA_UseGuardZone::Activate
bool Axon_Behaviour_BTA_UseGuardZone::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    bool bOk = true;
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_USE_GUARD_ZONE)) {
        return false;
    }

    const Axon_BehaviourParams_BTA_UseGuardZone &xUGZParams = static_cast<const Axon_BehaviourParams_BTA_UseGuardZone &>(xParams);

    Asura_Any_Type xAnyType;
    Asura_GuidAndUserData xGuidAndType;
    if (xUGZParams.m_xGuardZone.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) &&
        xAnyType.CopyTo<Asura_GuidAndUserData>(xGuidAndType)) {
        m_uGuardZoneGuid = xGuidAndType.m_uGuid;
    } else {
        bOk = false;
    }

    if (bOk) {
        return true;
    } else {
        SetInError(true);
        SetFinished(true);
        return false;
    }
}

// match: 0x01826060
// Axon_Behaviour_BTA_UseGuardZone::Deactivate
void Axon_Behaviour_BTA_UseGuardZone::Deactivate()
{
    SwitchToState(WAITING_FOR_GUARD_ZONE, NULL);
    Axon_Behaviour::Deactivate();
}

// match: 0x018260D0
// Axon_Behaviour_BTA_UseGuardZone::PostLoadInitialise
void Axon_Behaviour_BTA_UseGuardZone::PostLoadInitialise()
{
    Axon_Behaviour::PostLoadInitialise();

    if (m_iState == MOVING_TO_GUARD_POINT) {
        Asura_ServerNode_OrientedNode *pxGP = static_cast<Asura_ServerNode_OrientedNode *>(Asura_ServerEntity_Node::FindEntity(m_uGuardPointGuid));
        if (pxGP != NULL) {
            SwitchToState(MOVING_TO_GUARD_POINT, pxGP);
        } else {
            SwitchToState(WAITING_FOR_GUARD_POINT, NULL);
        }
    }
}

// match: 0x01826190
// Axon_Behaviour_BTA_UseGuardZone::Update
void Axon_Behaviour_BTA_UseGuardZone::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    m_fWaitTimer += fTimeslice;

    switch (m_iState) {
    case WAITING_FOR_GUARD_POINT:
        {
            if (m_fWaitTimer > 1.0f) {
                m_fWaitTimer -= 1.0f;
                const Asura_ServerNode_GuardZone *pxGZ = static_cast<const Asura_ServerNode_GuardZone *>(Asura_ServerEntity_Node::FindEntity(m_uGuardZoneGuid));
                if (pxGZ != NULL) {
                    Asura_ServerNode_OrientedNode *pxGP = pxGZ->GetRandomUnoccupiedGuardPoint();
                    if (pxGP != NULL) {
                        SwitchToState(MOVING_TO_GUARD_POINT, pxGP);
                    }
                } else {
                    SwitchToState(WAITING_FOR_GUARD_ZONE, NULL);
                }
            }
        }
        break;
    case WAITING_AT_GUARD_POINT:
        {
            if (m_fWaitTimer > 5.0f) {
                const Asura_ServerNode_GuardZone *pxGZ = static_cast<const Asura_ServerNode_GuardZone *>(Asura_ServerEntity_Node::FindEntity(m_uGuardZoneGuid));
                if (pxGZ != NULL) {
                    Asura_ServerNode_OrientedNode *pxGP = pxGZ->GetRandomUnoccupiedGuardPoint();
                    if (pxGP != NULL) {
                        SwitchToState(MOVING_TO_GUARD_POINT, pxGP);
                    } else {
                        m_fWaitTimer -= 1.0f;
                    }
                } else {
                    SwitchToState(WAITING_FOR_GUARD_ZONE, NULL);
                }
            }
        }
        break;
    case MOVING_TO_GUARD_POINT:
        {
            Axon_Behaviour_Movement *pxMovement = static_cast<Axon_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_MOVEMENT, false));
            if (pxMovement != NULL) {
                if (pxMovement->IsInError()) {
                    SwitchToState(WAITING_FOR_GUARD_POINT, NULL);
                } else if (pxMovement->IsFinished()) {
                    SwitchToState(WAITING_AT_GUARD_POINT, NULL);
                }
            } else {
                SwitchToState(WAITING_FOR_GUARD_POINT, NULL);
            }
            break;
        }
    default:
        m_uGuardZoneGuid = 999u;
        break;
    case WAITING_FOR_GUARD_ZONE:
        break;
    }
}






































// match: 0x01826470
// Axon_Behaviour_BTA_UseGuardZone::SwitchToState
void Axon_Behaviour_BTA_UseGuardZone::SwitchToState(int iNextState, Asura_ServerNode_OrientedNode *pxGP)
{
    switch (m_iState) {
    case WAITING_FOR_GUARD_ZONE:
    case WAITING_FOR_GUARD_POINT:
        {
            break;
        }
    case WAITING_AT_GUARD_POINT:
        {
            Asura_ServerNode_OrientedNode *pxOldGuardPoint = static_cast<Asura_ServerNode_OrientedNode *>(Asura_ServerEntity_Node::FindEntity(m_uGuardPointGuid));
            if (pxOldGuardPoint != NULL) {
                pxOldGuardPoint->SetIsOccupied(false);
            }
            m_uGuardPointGuid = 999u;
            break;
        }
    case MOVING_TO_GUARD_POINT:
        {
            if (iNextState != WAITING_AT_GUARD_POINT) {
                Asura_ServerNode_OrientedNode *pxOldGuardPoint = static_cast<Asura_ServerNode_OrientedNode *>(Asura_ServerEntity_Node::FindEntity(m_uGuardPointGuid));
                if (pxOldGuardPoint != NULL) {
                    pxOldGuardPoint->SetIsOccupied(false);
                }
                m_uGuardPointGuid = 999u;
            }
            StopMoving();
        }
        break;
    default:
        break;
    }

    m_iState = iNextState;
    m_fWaitTimer = 0.0f;

    switch (m_iState) {
    case WAITING_FOR_GUARD_POINT:
        {
            break;
        }
    case WAITING_AT_GUARD_POINT:
        {
            break;
        }
    case MOVING_TO_GUARD_POINT:
        {













            ASURA_ASSERT(pxGP, "Axon_Behaviour_BTA_UseGuardZone::SwitchToState - must supply a point when switching to MOVING_TO_GUARD_POINT");
            m_uGuardPointGuid = pxGP->GetGuid();
            pxGP->SetIsOccupied(true);
            if (!StartMoving(pxGP)) {
                SwitchToState(WAITING_FOR_GUARD_POINT, NULL);
            }
        }
        break;
    default:
        m_uGuardZoneGuid = 999u;
        break;
    }
}

// match: 0x018266D0
// Axon_Behaviour_BTA_UseGuardZone::StartMoving
bool Axon_Behaviour_BTA_UseGuardZone::StartMoving(const Asura_ServerNode_OrientedNode *pxGP)
{
    Axon_Behaviour_Movement *pxMovement = static_cast<Axon_Behaviour_Movement *>(CreateChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, NULL, true));
    if (pxMovement != NULL) {
        if (pxMovement->FindPathTo(pxGP->GetPosition())) {
            if (pxMovement->StartPathTraversal()) {
                return true;
            }
        }
    }
    return false;
}

// match: 0x018267A0
// Axon_Behaviour_BTA_UseGuardZone::StopMoving
void Axon_Behaviour_BTA_UseGuardZone::StopMoving()
{
    DestroyChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, true, false);
}

// match: 0x01826800
// Axon_Behaviour_BTA_UseGuardZone::RenderDebugInfo
void Axon_Behaviour_BTA_UseGuardZone::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s: GZ %u, GP %u, %s", GetParams().GetName(), m_uGuardZoneGuid, m_uGuardPointGuid, s_aszStateStrings[m_iState]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
