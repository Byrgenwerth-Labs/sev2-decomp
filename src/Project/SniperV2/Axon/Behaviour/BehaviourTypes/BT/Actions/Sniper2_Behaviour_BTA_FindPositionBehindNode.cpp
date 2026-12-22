#include "Sniper2_Behaviour_BTA_FindPositionBehindNode.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_FindPositionBehindNode.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
#include "Network/Asura_Guid.h"
#include "Entity/Locations/OrientedNode/Asura_ServerNode_OrientedNode.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"



















// match: 0x01487B20
// Sniper2_Behaviour_BTA_FindPositionBehindNode::Sniper2_Behaviour_BTA_FindPositionBehindNode
Sniper2_Behaviour_BTA_FindPositionBehindNode::Sniper2_Behaviour_BTA_FindPositionBehindNode(Axon_Project_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_FINDPOSITIONBEHINDNODE, xBrain), m_xProjectBrain(xBrain), m_uNodeGuid(ASURA_GUID_UNREGISTERED)
{

}

// match: 0x01487C70
// Sniper2_Behaviour_BTA_FindPositionBehindNode::IsBaseOrDerivativeOf
bool Sniper2_Behaviour_BTA_FindPositionBehindNode::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_FINDPOSITIONBEHINDNODE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x01487CF0
// Sniper2_Behaviour_BTA_FindPositionBehindNode::ReadFromChunkStream
void Sniper2_Behaviour_BTA_FindPositionBehindNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_FindPositionBehindNode::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x01487E20
// Sniper2_Behaviour_BTA_FindPositionBehindNode::WriteToChunkStream
void Sniper2_Behaviour_BTA_FindPositionBehindNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x01487E90
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_Behaviour_BTA_FindPositionBehindNode::Activate
bool Sniper2_Behaviour_BTA_FindPositionBehindNode::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    const Axon_BehaviourParams &xParams = GetParams();
    Asura_Any_Type xAnyType;

    if (xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTA_FINDPOSITIONBEHINDNODE)) {

        const Sniper2_BehaviourParams_BTA_FindPositionBehindNode &xFPBNParams = static_cast<const Sniper2_BehaviourParams_BTA_FindPositionBehindNode &>(xParams);

        Asura_Guid_Wrapper xGuid(ASURA_GUID_UNREGISTERED);

        if (xFPBNParams.m_xNodeGuid.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Guid_Wrapper>(xGuid)) {

            m_uNodeGuid = xGuid.m_uGuid;
        }
        else {


            bOk = false;
        }
        // RULE-EXCEPTION: R17, empty then-branch: the PDB puts the jmp over the else on line 100 and no code on 97-99
        if (xFPBNParams.m_xDistance.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(m_fDistance)) {


        }
        else {


            bOk = false;
        }

        Asura_ServerNode_OrientedNode *pxOriNode = static_cast<Asura_ServerNode_OrientedNode *>(Asura_ServerEntity_Node::FindEntity(m_uNodeGuid));

        if (pxOriNode != NULL) {

            Asura_Vector_3 xPos(Asura_Maths::ZeroVector3);
            Asura_Quat xOrientQ;
            pxOriNode->GetOrientation(xOrientQ);
            Asura_Matrix_3x3 xMat;
            xOrientQ.ToMatrix(xMat);
            Asura_Vector_3 xFwd(xMat.e13, xMat.e23, xMat.e33);
            xPos = pxOriNode->GetPosition() - xFwd * m_fDistance;
            bOk = DoSetBlackboardVar(xFPBNParams.m_xBlackboardVarPos, xPos);
        }
    }

    if (!bOk) {

        SetInError(true);
    }

    SetFinished(true);

    return bOk;
}


// match: 0x014882B0
// Sniper2_Behaviour_BTA_FindPositionBehindNode::RenderDebugInfo
void Sniper2_Behaviour_BTA_FindPositionBehindNode::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);


    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2u, "A: Find Position Behind Node ");
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
