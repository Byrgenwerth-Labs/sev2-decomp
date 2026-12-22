#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Node.h"
#include "Behaviour/BehaviourParamsTypes/Axon_BehaviourParams_GS2Node.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Actor.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Entity/Locations/OrientedNode/GamesceneNode/Asura_ServerNode_GS2Node.h"
#include "Entity/Locations/Spline/GamesceneSpline/Asura_ServerNode_GS2Spline.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Anim_Change.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_ExitGamescene.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Font_System.h"

// data: 0x01A3AF3C
const char *Axon_Behaviour_GS2Node::s_pszStateStrings[NUM_STATES] = {
    "UNSET",
    "WAITING",
    "FINISHED"
};

































// match: 0x01805630
// Axon_Behaviour_GS2Node::Axon_Behaviour_GS2Node
Axon_Behaviour_GS2Node::Axon_Behaviour_GS2Node(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_GS2_NODE, xBrain)
    , m_iState(UNSET)
    , m_bStopHere(false)
    , m_uAnimSet(0xFFFFFFFFu)
    , m_iExitConditions(0)
    , m_fExitWaitTime(0.0f)
    , m_uLinkToTake(999u)
    , m_fRemainingTimeslice(0.0f)
{
}

// match: 0x01805910
// Axon_Behaviour_GS2Node::Axon_Behaviour_GS2Node
Axon_Behaviour_GS2Node::Axon_Behaviour_GS2Node(const unsigned int uBehaviourType, Axon_Brain &xBrain)
    : PARENT(uBehaviourType, xBrain)
    , m_iState(UNSET)
    , m_bStopHere(false)
    , m_uAnimSet(0xFFFFFFFFu)
    , m_iExitConditions(0)
    , m_fExitWaitTime(0.0f)
    , m_uLinkToTake(999u)
    , m_fRemainingTimeslice(0.0f)
{
}

// match: 0x018059E0
// Axon_Behaviour_GS2Node::IsBaseOrDerivativeOf
bool Axon_Behaviour_GS2Node::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_GS2_NODE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}








































// match: 0x01805A60
// Axon_Behaviour_GS2Node::RenderDebugInfo
void Axon_Behaviour_GS2Node::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    if (m_iState == WAITING) {
        if (m_iExitConditions == 1) {
            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "GS2 Node: WAITING - timeout in %0.2f", m_fExitWaitTime);
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        } else if (m_iExitConditions == 2) {
            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2u, "GS2 Node: WAITING - for anims finished");
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        } else if (m_iExitConditions == 3) {
            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2u, "GS2 Node: WAITING - for next node free");
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        } else {
            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2u, "GS2 Node: WAITING - no exit condition");
            xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        }
        return;
    }

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "GS2 Node: %s", s_pszStateStrings[m_iState]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}





















// match: 0x01805D60
// Axon_Behaviour_GS2Node::ReadFromChunkStream
void Axon_Behaviour_GS2Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_GS2Node::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    Axon_Behaviour::ReadFromChunkStream(xStream);

    if (uVersion == 0u) {
        xStream >> m_iState;
        xStream >> m_bStopHere;
        xStream >> m_uAnimSet;
        xStream >> m_iExitConditions;
        xStream >> m_fExitWaitTime;
        xStream >> m_uLinkToTake;
    }
}

// match: 0x01805F00
// Axon_Behaviour_GS2Node::WriteToChunkStream
void Axon_Behaviour_GS2Node::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    Axon_Behaviour::WriteToChunkStream(xStream);
    xStream << m_iState;
    xStream << m_bStopHere;
    xStream << m_uAnimSet;
    xStream << m_iExitConditions;
    xStream << m_fExitWaitTime;
    xStream << m_uLinkToTake;
}



// match: 0x01805FE0
// Axon_Behaviour_GS2Node::HandleParams
void Axon_Behaviour_GS2Node::HandleParams(const Axon_BehaviourParams *pxParams)
{
    Axon_Behaviour::HandleParams(pxParams);

    ASURA_ASSERT(pxParams->IsBaseOrDerivativeOf( AXON_BP_TYPE_GS2_NODE ), "Axon_Behaviour_GS2Node::HandleParams - unexpected params type");
    if (pxParams->IsBaseOrDerivativeOf(AXON_BP_TYPE_GS2_NODE)) {
        const Axon_BehaviourParams_GS2Node *pxNodeParams = static_cast<const Axon_BehaviourParams_GS2Node *>(pxParams);
        m_bStopHere = pxNodeParams->m_bStopHere;
        m_uAnimSet = pxNodeParams->m_uAnimSet;
        m_iExitConditions = pxNodeParams->m_iExitCondition;
        m_fExitWaitTime = Asura_Random::GetFloat(pxNodeParams->m_fMinExitWaitTime, pxNodeParams->m_fMaxExitWaitTime);
        SetRequestUpdateOnFinish(pxParams->ShouldRequestUpdateOnFinish());
    }
}
// match: 0x01806150
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Axon_Behaviour_GS2Node::HandleMessage
bool Axon_Behaviour_GS2Node::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case 103:
        {
            const Axon_Msg_GS2_Anim_Change *pxAnimChangeMsg = static_cast<const Axon_Msg_GS2_Anim_Change *>(pxMessage->GetData());
            m_uAnimSet = pxAnimChangeMsg->GetAnimSet();
            GetBrain().PlayAnimTemplate(m_uAnimSet, true, Asura_Vector_3(LargeFloat, LargeFloat, LargeFloat), Asura_Maths::IdentityMatrix3x3);
            return true;
        }
    case 101:
        {
            if (m_iState != FINISHED) {
                const Axon_Msg_GS2_ExitGamescene *pxEGMsg = static_cast<const Axon_Msg_GS2_ExitGamescene *>(pxMessage->GetData());
                if (pxEGMsg != NULL && pxEGMsg->ShouldPreserveMomentum()) {
                    Asura_Vector_3 xAnimVelocity;
                    if (GetBrain().GetAnimVelocity(xAnimVelocity)) {
                        Asura_Matrix_3x3 xOrientM;
                        GetBrain().GetOrientation(xOrientM);
                        xAnimVelocity = xAnimVelocity * xOrientM;
                        GetBrain().SetVelocity(xAnimVelocity, Axon_Brain::s_xStandardSetParams);
                    }
                }
                SwitchToState(FINISHED);
            }
            return true;
        }
    default:
        return Axon_Behaviour::HandleMessage(pxMessage);
    }
}

// match: 0x01806490
// Axon_Behaviour_GS2Node::Activate
bool Axon_Behaviour_GS2Node::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    if (GetGSActorBehaviour()) {
        if (m_bStopHere) {
            SwitchToState(WAITING);
        } else {
            SwitchToState(FINISHED);
        }
        return true;
    } else {
        SetInError(true);
        return false;
    }
}

// match: 0x01806540
// Axon_Behaviour_GS2Node::Deactivate
void Axon_Behaviour_GS2Node::Deactivate()
{
    SwitchToState(UNSET);
    Axon_Behaviour::Deactivate();
}

// match: 0x018065A0
// Axon_Behaviour_GS2Node::PerFrameUpdate
void Axon_Behaviour_GS2Node::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);
    m_fRemainingTimeslice = fTimeslice;
    if (IsInError() || IsFinished()) {
        return;
    }

    switch (m_iState) {
    case WAITING:
        if (UpdateExitConditions(fTimeslice)) {
            SwitchToState(FINISHED);
        }
        break;
    default:
        break;
    }
    m_fRemainingTimeslice = 0.0f;
}

// match: 0x018066A0
// Axon_Behaviour_GS2Node::InitialiseExitConditions
bool Axon_Behaviour_GS2Node::InitialiseExitConditions()
{
    switch (m_iExitConditions) {
    case 0:
        return true;
    case 1:
        return true;
    case 2:
        return true;
    case 3:
        {
            const Asura_ServerNode_GS2Node *pxNode = Asura_ServerNode_GS2Node::FindEntity(GetGSActorBehaviour()->GetCurrentEntityGuid());
            if (pxNode != NULL) {
                m_uLinkToTake = 999u;

                if (GetGSActorBehaviour()->GetRoute().Size() > 0) {
                    const unsigned int uRouteLink = GetGSActorBehaviour()->GetRoute().Front()->Data();
                    for (unsigned int u = 0u; u < pxNode->GetNumberLinks(); ++u) {
                        if (pxNode->GetLink(u) == uRouteLink) {
                            m_uLinkToTake = uRouteLink;
                            GetGSActorBehaviour()->IncrementAlongRoute();
                            return true;
                        }
                    }

                    if (m_uLinkToTake == 999u) {
                        GetGSActorBehaviour()->ClearRoute();
                    }
                }

                if (GetGSActorBehaviour()->GetLinksToTake().Size() > 0) {
                    for (Asura_LinkList_ConstIt<unsigned int> xIt(GetGSActorBehaviour()->GetLinksToTake()); !xIt.Done(); xIt.Next()) {
                        const unsigned int uLinkToTake = *xIt.GetCurrent();
                        for (unsigned int u = 0u; u < pxNode->GetNumberLinks(); ++u) {
                            if (pxNode->GetLink(u) == uLinkToTake) {
                                m_uLinkToTake = uLinkToTake;
                                return true;
                            }
                        }
                    }
                }

                return true;
            }
            return false;
        }
    default:
        return false;
    }
}

// match: 0x01806A40
// Axon_Behaviour_GS2Node::UpdateExitConditions
bool Axon_Behaviour_GS2Node::UpdateExitConditions(const float fTimeslice)
{
    switch (m_iExitConditions) {
    case 0:
        return false;
    case 1:
        m_fExitWaitTime -= fTimeslice;
        return m_fExitWaitTime <= 0.0f;
    case 2:
        return (m_uAnimSet == 0xFFFFFFFFu) || GetBrain().AnimTemplateIsFinished(m_uAnimSet);
    case 3:
        if (m_uLinkToTake == 999u) {
            if (GetLinkToNextFreeNode(m_uLinkToTake)) {
                return m_uLinkToTake != 999u;
            } else {
                m_uLinkToTake = 999u;
                SetInError(true);
                return true;
            }
        } else {
            Asura_ServerNode_GS2Node *pxNextNode = NULL;
            Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(m_uLinkToTake);
            if (pxLink != NULL) {
                pxNextNode = Asura_ServerNode_GS2Node::FindEntity(pxLink->GetTargetGuid());
            }
            if (pxNextNode != NULL) {
                return !pxNextNode->IsOccupied() && !pxNextNode->HasPendingActors();
            } else {
                m_uLinkToTake = 999u;
                SetInError(true);
                return true;
            }
        }
    default:
        return true;
    }
}

// match: 0x01806CB0
// Axon_Behaviour_GS2Node::ShutdownExitConditions
void Axon_Behaviour_GS2Node::ShutdownExitConditions()
{
}

// match: 0x01806CF0
// stop: relocation CRC 0x835DA0B3 vs 0x633ACB43 (data CRC and all instructions/referents identical; $LN label numbering)
// Axon_Behaviour_GS2Node::SwitchToState
void Axon_Behaviour_GS2Node::SwitchToState(Axon_Behaviour_GS2Node::State iState)
{
    switch (m_iState) {
    case WAITING:
        ShutdownExitConditions();
        GetBrain().StopCurrentAnimTemplate();
        break;
    case FINISHED:
        SetFinished(false);
        break;
    default:
        break;
    }

    m_iState = iState;

    switch (m_iState) {
    case WAITING:
        {
            Axon_Behaviour_GS2Actor *const pxParentBehaviour = GetGSActorBehaviour();
            if (pxParentBehaviour == NULL) {
                SetInError(true);
                SwitchToState(FINISHED);
                return;
            }

            const Asura_ServerNode_GS2Node *pxNode = Asura_ServerNode_GS2Node::FindEntity(pxParentBehaviour->GetCurrentEntityGuid());
            if (pxNode != NULL) {
                Asura_Matrix_3x3 xNodeOrientM;
                pxNode->GetOrientation(xNodeOrientM);
                GetBrain().SetOrientation(xNodeOrientM, Axon_Brain::SetParams(false, 2u));
                GetBrain().SetLookDirection(xNodeOrientM.GetColumn2(), Axon_Brain::SetParams(false, 2u));
                GetBrain().EnableOwnerPhysicsCollisions(pxNode->ShouldTestForCollisions());
            } else {
                SetInError(true);
                SwitchToState(FINISHED);
                return;
            }

            GetBrain().PlayAnimTemplate(m_uAnimSet, true, Asura_Vector_3(LargeFloat, LargeFloat, LargeFloat), Asura_Maths::IdentityMatrix3x3);

            if (!InitialiseExitConditions()) {
                SetInError(true);
                SwitchToState(FINISHED);
            }
        }
        break;
    case FINISHED:
        SetFinished(true);
        break;
    default:
        break;
    }
}

// match: 0x01807130
// Axon_Behaviour_GS2Node::GetLinkToNextFreeNode
bool Axon_Behaviour_GS2Node::GetLinkToNextFreeNode(unsigned int &uLinkGuid) const
{
    uLinkGuid = 999u;
    const Asura_ServerNode_GS2Node *pxOurNode = Asura_ServerNode_GS2Node::FindEntity(GetGSActorBehaviour()->GetCurrentEntityGuid());
    if (pxOurNode == NULL) {
        return false;
    }

    unsigned int uNumAvailableNodes = 0u;
    for (unsigned int u = 0u; u < pxOurNode->GetNumberLinks(); ++u) {
        const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxOurNode->GetLink(u));
        if (pxLink == NULL) {
            return false;
        }
        if (!pxLink->IsAvailable()) {
            continue;
        }
        const Asura_ServerNode_GS2Node *pxNextNode = Asura_ServerNode_GS2Node::FindEntity(pxLink->GetTargetGuid());
        if (pxNextNode == NULL) {
            return false;
        }
        if (!pxNextNode->IsAvailable()) {
            continue;
        }
        ++uNumAvailableNodes;
    }

    if (uNumAvailableNodes == 0u) {
        return true;
    }

    const unsigned int uRandomLink = Asura_Random::GetIntU(0u, uNumAvailableNodes - 1);
    uNumAvailableNodes = 0u;
    for (unsigned int u = 0u; u < pxOurNode->GetNumberLinks(); ++u) {
        const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxOurNode->GetLink(u));
        if (pxLink == NULL) {
            return false;
        }
        if (!pxLink->IsAvailable()) {
            continue;
        }
        const Asura_ServerNode_GS2Node *pxNextNode = Asura_ServerNode_GS2Node::FindEntity(pxLink->GetTargetGuid());
        if (pxNextNode == NULL) {
            return false;
        }
        if (!pxNextNode->IsAvailable()) {
            continue;
        }
        if (uNumAvailableNodes == uRandomLink) {
            uLinkGuid = pxLink->GetGuid();
            return true;
        }
        ++uNumAvailableNodes;
    }

    return true;
}
