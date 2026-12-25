#include "Axon_Behaviour_BTD_LockNode.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_LockNode.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_LOS.h"
#include "Entity/Locations/Asura_ServerEntity_Node.h"
#include "Rendering/Asura_Font_System.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"



































// match: 0x01845C40
// Axon_Behaviour_BTD_LockNode::Axon_Behaviour_BTD_LockNode
Axon_Behaviour_BTD_LockNode::Axon_Behaviour_BTD_LockNode(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_LOCK_NODE, xBrain)
    , m_uNodeGuid(ASURA_GUID_UNREGISTERED)
{
}
// match: 0x01845D80
// Axon_Behaviour_BTD_LockNode::IsBaseOrDerivativeOf
bool Axon_Behaviour_BTD_LockNode::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_LOCK_NODE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01845E00
// Axon_Behaviour_BTD_LockNode::Activate
bool Axon_Behaviour_BTD_LockNode::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    if (GetNodeGuid()) {
        LockNode(true);
    } else {
        SetFinished(true);
        SetInError(true);
        return false;
    }

    if (!GetChild()) {
        SetFinished(true);
        return true;
    } else {
        if (GetChild()->Activate()) {
            SetFinished(GetChild()->IsFinished());
            SetInError(GetChild()->IsInError());
            return true;
        } else {
            SetFinished(true);
            SetInError(true);
            return false;
        }
    }
}


// match: 0x01845F90
// Axon_Behaviour_BTD_LockNode::Deactivate
void Axon_Behaviour_BTD_LockNode::Deactivate()
{
    LockNode(false);
    Axon_Behaviour::Deactivate();
}
// match: 0x01845FF0
// Axon_Behaviour_BTD_LockNode::LockNode
void Axon_Behaviour_BTD_LockNode::LockNode(bool bLock)
{
    if (m_uNodeGuid == ASURA_GUID_UNREGISTERED) {
        return;
    }

    Asura_ServerEntity_Node *pxNode = Asura_ServerEntity_Node::FindEntity(m_uNodeGuid);
    if (pxNode != NULL) {
        pxNode->SetIsOccupied(bLock);
    }
}








// match: 0x01846090
// Axon_Behaviour_BTD_LockNode::ReadFromChunkStream
void Axon_Behaviour_BTD_LockNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_LockNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {
        xStream >> m_uNodeGuid;
    }
}

// match: 0x018461E0
// Axon_Behaviour_BTD_LockNode::WriteToChunkStream
void Axon_Behaviour_BTD_LockNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_uNodeGuid;
}
// match: 0x01846260
// stop: relocation CRC: $LN base +1 ($LN6..$LN9 -> $LN7..$LN10); gaps 165..173 and 175..179 (remastered UpdateNodeGuid identical); both empty if and empty else give 0 bytes and exact CRC
// Axon_Behaviour_BTD_LockNode::GetNodeGuid
bool Axon_Behaviour_BTD_LockNode::GetNodeGuid()
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_LOCK_NODE)) {
        return false;
    }

    const Axon_BehaviourParams_BTD_LockNode &xLNParams = static_cast<const Axon_BehaviourParams_BTD_LockNode &>(xParams);

    Asura_Any_Type xAnyType;
    if (xLNParams.m_xNode.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty)) {
        Asura_GuidAndUserData xGnT;
        if (xAnyType.CopyTo<Asura_GuidAndUserData>(xGnT)) {
            m_uNodeGuid = xGnT.m_uGuid;
            return true;
        }
    }

    return false;
}












// match: 0x018463E0
// Axon_Behaviour_BTD_LockNode::RenderDebugInfo
void Axon_Behaviour_BTD_LockNode::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "D: %s: %u", GetParams().GetName(), m_uNodeGuid);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}



























































// match: 0x018464E0
// Axon_Behaviour_BTD_LockNode::Update
void Axon_Behaviour_BTD_LockNode::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    if (GetChild()) {
        SetFinished(GetChild()->IsFinished());
        SetInError(GetChild()->IsInError());
        return;
    }

    SetFinished(true);
}
