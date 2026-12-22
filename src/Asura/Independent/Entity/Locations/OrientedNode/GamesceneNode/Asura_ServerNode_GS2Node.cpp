#include "Entity/Locations/OrientedNode/GamesceneNode/Asura_ServerNode_GS2Node.h"
#include "AI/Asura_AI_Navigation.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_String.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Set_Link_Weight.h"
#include "Rendering/Asura_Font_System.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Collections/Asura_Collection_BitSet.h"
// data: 0x01BA2D48
Asura_Hashed_List<Asura_ServerNode_GS2Node> Asura_ServerNode_GS2Node::s_xList(7);
#include "Core/Asura_KDTree.h"
#include "Core/Asura_Spline.h"
#include "Core/Asura_StaticBVH.h"
#include "Entity/ASURA_ENTITY_EVENT.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Rendering/Asura_Overlay_Quad.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourParamsTypes/Axon_BehaviourParams_GS2Node.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Interface.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Node.h"
#include "Core/Axon_Messages.h"
























// match: 0x00DE1740
Asura_ServerNode_GS2Node::Asura_ServerNode_GS2Node(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerNode_OrientedNode(usClassification, uGuid)
    , m_uFlags(0u)
    , m_pfLinkWeights(NULL)
    , m_uBTHashID(0u)
    , m_usWaypointID(65535)
{
    m_bTestForCollisions = 1;
    s_xList.AddToList(this, true);
}

// match: 0x00DE1980
Asura_ServerNode_GS2Node::~Asura_ServerNode_GS2Node()
{
    if (m_pfLinkWeights != NULL) {
        delete[] m_pfLinkWeights;
        m_pfLinkWeights = NULL;
    }
    if (m_bUsingBespokeBT) {
        Axon_BehaviourTree_System::DestroyBT(m_uBTHashID);
    }
    m_xOccupierGuids.Clear();
    s_xList.RemoveFromList(this);
}





// match: 0x00DE1A70
bool Asura_ServerNode_GS2Node::HandleMessage(const Asura_Message *pxMessage)
{
    bool bHandled = false;
    if (GetBespokeBTParams() != NULL) {
        bHandled = GetBespokeBTParams()->DoHandleMessage(pxMessage);
    }

    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_AXON_GS2_PATHFIND_TO_NODE:
    case ASURA_MSG_AXON_GS2_DONT_STOP_AT_NODE:
    case ASURA_MSG_AXON_GS2_TAKE_LINK:
    case ASURA_MSG_AXON_GS2_LEAVE_NODE:
    case ASURA_MSG_AXON_GS2_ANIM_CHANGE:
    case ASURA_MSG_AXON_GS2_USE_NODE:
    case ASURA_MSG_CONTAINER_CHANGE_STATE:
    case ASURA_MSG_CONTAINER_CHANGE_STATE_EXTENDED:
    case ASURA_MSG_CONTAINER_CHANGE_STATE_MULTIPLE_INPUTS:
    case ASURA_MSG_AXON_SET_BEHAVIOUR_TREE:
    case ASURA_MSG_ATTACHMENT_CREATE:
    case ASURA_MSG_ATTACHMENT_DESTROY:
    case ASURA_MSG_ATTACHMENT_DETACH:
    case ASURA_MSG_ATTACHMENT_HIDE:
    case ASURA_MSG_ATTACHMENT_UNHIDE:
    case ASURA_MSG_ATTACHMENT_CONTAINER_CHANGESTATE:
    case ASURA_MSG_EXPRESSION: {
        for (Asura_LinkList_ConstIt<unsigned int> xIt(m_xOccupierGuids); !xIt.Done(); xIt.Next()) {
            Asura_Network::Forward(pxMessage, *xIt.GetCurrent(), GetGuid(), false, true);
        }
        bHandled = true;
        break;
    }
    case ASURA_MSG_AXON_GS2_EXIT_GAMESCENE: {
        Asura_LinkList<unsigned int> xOccupierCopy(m_xOccupierGuids);
        for (Asura_LinkList_ConstIt<unsigned int> xIt(xOccupierCopy); !xIt.Done(); xIt.Next()) {
            Asura_Network::Forward(pxMessage, *xIt.GetCurrent(), GetGuid(), false, true);
        }
        bHandled = true;
        break;
    }
    case ASURA_MSG_AXON_GS2_SET_LINK_WEIGHT: {
        const Axon_Msg_GS2_Set_Link_Weight *pxSLWMsg = static_cast<const Axon_Msg_GS2_Set_Link_Weight *>(pxMessage->GetData());
        const Axon_Msg_GS2_Set_Link_Weight::BoolGuidWeight *const pxBGWArray = pxSLWMsg->GetBGWArray();
        for (unsigned int u = 0; u < pxSLWMsg->GetNumEntries(); ++u) {
            if (!pxBGWArray[u].m_bInUse) {
                continue;
            }
            for (unsigned int v = 0; v < GetNumberLinks(); ++v) {
                if (pxBGWArray[u].m_uLinkGuid == GetLink(v)) {
                    m_pfLinkWeights[v] = pxBGWArray[u].m_fWeight;
                    break;
                }
            }
        }
        m_bUseLinkWeights = 1;
        bHandled = true;
        break;
    }
    default:
        break;
    }

    return bHandled ? true : Asura_ServerEntity_Node::HandleMessage(pxMessage);
}






















// match: 0x00DE1FD0
void Asura_ServerNode_GS2Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    Asura_ServerNode_OrientedNode::ReadFromChunkStream(xStream);

    if (uVersion == 9u) {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;

        unsigned int uNumOccupiers;
        xStream >> uNumOccupiers;
        for (unsigned int u = 0; u < uNumOccupiers; ++u) {
            unsigned int uOccupierGuid;
            xStream >> uOccupierGuid;
            m_xOccupierGuids.Push_Back(uOccupierGuid);
        }

        if (m_bUsingBespokeBT) {
            Asura_String xBTName;
            GetDefaultBTName(xBTName);










            Axon_BehaviourTree *pxBespokeBT = new Axon_BehaviourTree(xBTName);
            bool bOk = false;
            if (pxBespokeBT != NULL) {
                m_uBTHashID = pxBespokeBT->GetHashID();
                if (pxBespokeBT->ReadFromChunkStream(xStream)) {
                    pxBespokeBT->SetHashID(m_uBTHashID);
                    bOk = Axon_BehaviourTree_System::AddBT(pxBespokeBT);
                }
            }
            if (!bOk) {
                delete pxBespokeBT;
                m_bUsingBespokeBT = 0;
                m_uBTHashID = 0u;
            }
        } else {
            xStream >> m_uBTHashID;
        }

        if (GetNumberLinks() != 0) {













            m_pfLinkWeights = new float[GetNumberLinks()];
            Asura_ReadFromStream_Array_Wrapper<float> xWeightArray(GetNumberLinks(), m_pfLinkWeights);
            xStream >> xWeightArray;
        }

        unsigned short usBool;
        xStream >> usBool;
        xStream >> m_usWaypointID;
    } else if (uVersion == 8u) {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;

        unsigned int uNumOccupiers;
        xStream >> uNumOccupiers;
        for (unsigned int u = 0; u < uNumOccupiers; ++u) {
            unsigned int uOccupierGuid;
            xStream >> uOccupierGuid;
            m_xOccupierGuids.Push_Back(uOccupierGuid);
        }

        SetBlueprintTypeHashID(0xCE7C09B1u);
        unsigned int uStructureTypeBPHashID;
        xStream >> uStructureTypeBPHashID;
        SetBlueprintHashID(uStructureTypeBPHashID);

        if (m_bUsingBespokeBT) {
            Asura_String xBTName;
            GetDefaultBTName(xBTName);












            Axon_BehaviourTree *pxBespokeBT = new Axon_BehaviourTree(xBTName);
            bool bOk = (pxBespokeBT != NULL);
            if (bOk) {
                bOk = pxBespokeBT->ReadFromChunkStream(xStream) && Axon_BehaviourTree_System::AddBT(pxBespokeBT);
            }
            if (bOk) {
                m_uBTHashID = pxBespokeBT->GetHashID();
            } else {
                delete pxBespokeBT;
                m_bUsingBespokeBT = 0;
            }
        } else {
            xStream >> m_uBTHashID;
        }

        if (GetNumberLinks() != 0) {











            m_pfLinkWeights = new float[GetNumberLinks()];
            Asura_ReadFromStream_Array_Wrapper<float> xWeightArray(GetNumberLinks(), m_pfLinkWeights);
            xStream >> xWeightArray;
        }

        unsigned short usBool;
        xStream >> usBool;
        xStream >> m_usWaypointID;
    } else if (uVersion == 7u) {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;

        unsigned int uNumOccupiers;
        xStream >> uNumOccupiers;
        for (unsigned int u = 0; u < uNumOccupiers; ++u) {
            unsigned int uOccupierGuid;
            xStream >> uOccupierGuid;
            m_xOccupierGuids.Push_Back(uOccupierGuid);
        }

        SetBlueprintTypeHashID(0xCE7C09B1u);
        unsigned int uStructureTypeBPHashID;
        xStream >> uStructureTypeBPHashID;
        SetBlueprintHashID(uStructureTypeBPHashID);

        int iBehaviourSet;
        xStream >> iBehaviourSet;

        bool bOk = false;
        Axon_BehaviourParams *pxParams = Axon_BehaviourParams::ReadTreeFromChunkStream(xStream, bOk);
        if (bOk && pxParams != NULL) {
            Asura_String xBTName;
            GetDefaultBTName(xBTName);
















            Axon_BehaviourTree *pxBespokeBT = new Axon_BehaviourTree(xBTName);
            if (pxBespokeBT != NULL) {
                pxBespokeBT->AdoptNodes(pxParams);
                if (Axon_BehaviourTree_System::AddBT(pxBespokeBT)) {
                    m_bUsingBespokeBT = 1;
                    m_uBTHashID = pxBespokeBT->GetHashID();
                } else {
                    delete pxBespokeBT;
                }
            } else {
                delete pxParams;
            }
        } else {
            delete pxParams;
        }

        if (GetNumberLinks() != 0) {













            m_pfLinkWeights = new float[GetNumberLinks()];
            Asura_ReadFromStream_Array_Wrapper<float> xWeightArray(GetNumberLinks(), m_pfLinkWeights);
            xStream >> xWeightArray;
        }

        unsigned short usBool;
        xStream >> usBool;
        xStream >> m_usWaypointID;
    } else {






















































































































































































































































































































































































































































































































































        ASURA_ASSERTF(false, "Asura_ServerNode_GS2Node::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}
// match: 0x00DE2F40
void Asura_ServerNode_GS2Node::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    Asura_ServerNode_OrientedNode::WriteToChunkStream(xStream);

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
    xFlagsBitfield.Add(m_bTestForCollisions, 1u);
    xFlagsBitfield.Add(m_bFollowSurface, 1u);
    xFlagsBitfield.Add(m_bFollowSurfaceTools, 1u);
    xFlagsBitfield.Add(m_bUseLinkWeights, 1u);
    xFlagsBitfield.Add(m_uPendingCount, 8u);
    xFlagsBitfield.Add(m_bIgnoreCollisions, 1u);
    xFlagsBitfield.Add(m_bUsingBespokeBT, 1u);
    xStream << xFlagsBitfield;

    const unsigned int uNumOccupiers = m_xOccupierGuids.Size();
    xStream << uNumOccupiers;
    for (Asura_LinkList_ConstIt<unsigned int> xIt(m_xOccupierGuids); !xIt.Done(); xIt.Next()) {
        xStream << *xIt.GetCurrent();
    }

    if (m_bUsingBespokeBT) {
        Axon_BehaviourTree *pxBespokeBT = Axon_BehaviourTree_System::GetBT(m_uBTHashID);
        if (pxBespokeBT != NULL) {
            pxBespokeBT->WriteToChunkStream(xStream);
        } else {











            ASURA_ASSERT(false, "Asura_ServerNode_GS2Node::WriteToChunkStream - we must have a BT to write or the chunk data will be wrong");
            Axon_BehaviourTree xBT;
            xBT.WriteToChunkStream(xStream);
        }
    } else {
        xStream << m_uBTHashID;
    }

    Asura_WriteToStream_Array_Wrapper<float> xWeightArray(GetNumberLinks(), m_pfLinkWeights);
    xStream << xWeightArray;

    xStream << static_cast<unsigned short>(0);
    xStream << m_usWaypointID;
}








// match: 0x00DE3310
bool Asura_ServerNode_GS2Node::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    if (usClassification == AsuraEntityClass_GS2Node) {
        return true;
    }
    return Asura_ServerNode_OrientedNode::IsBaseOrDerivativeOf(usClassification);
}

// match: 0x00DE3380
bool Asura_ServerNode_GS2Node::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (uProperty == 0x171B2721u) {
        Asura_GuidAndUserData xGnT(999u, 2);
        if (m_xOccupierGuids.Size() > 0) {
            xGnT.m_uGuid = m_xOccupierGuids.Back()->Data();
        }
        xValue = xGnT;
        return true;
    } else {
        return Asura_ServerNode_OrientedNode::GetProperty(uProperty, xValue, xAdditionalData);
    }
}




// match: 0x00DE3480
void Asura_ServerNode_GS2Node::EnterNode(const unsigned int uActorGuid)
{

    ASURA_ASSERT(!m_xOccupierGuids.Find( uActorGuid ), "Asura_ServerNode_GS2Node::EnterNode - guid already registered");
    SetIsOccupied(true);
    m_xOccupierGuids.Push_Front(uActorGuid);
    SendMessagesForEvent(11);
}


// match: 0x00DE3580
void Asura_ServerNode_GS2Node::ExitNode(const unsigned int uActorGuid)
{

    ASURA_ASSERT(m_xOccupierGuids.Find( uActorGuid ), "Asura_ServerNode_GS2Node::ExitNode - guid not registered");
    SendMessagesForEvent(115);
    m_xOccupierGuids.Remove(uActorGuid);
    SetIsOccupied(m_xOccupierGuids.Size() > 0);
}


// match: 0x00DE3690
Axon_BehaviourTree *Asura_ServerNode_GS2Node::GetBT() const
{
    return Axon_BehaviourTree_System::GetBT(m_uBTHashID);
}
// match: 0x00DE36F0
Axon_BehaviourParams *Asura_ServerNode_GS2Node::GetBespokeBTParams() const
{
    if (m_bUsingBespokeBT) {
        Axon_BehaviourTree *pxBespokeBT = Axon_BehaviourTree_System::GetBT(m_uBTHashID);
        return (pxBespokeBT != NULL) ? pxBespokeBT->GetRootNode() : NULL;
    } else {
        return NULL;
    }
}




// match: 0x00DE37E0
void Asura_ServerNode_GS2Node::DoRenderDebugInfo()
{
    Asura_Hashed_List<Asura_ServerNode_GS2Node> *pxGS2NodeList = GetList();
    Asura_Hashed_List_It<Asura_ServerNode_GS2Node> xIt(pxGS2NodeList, true);
    while (!xIt.Done()) {
        Asura_ServerNode_GS2Node *pxGS2Node = xIt.GetCurrent();
        xIt.Next();
        if (pxGS2Node != NULL) {
            pxGS2Node->RenderDebugInfo();
        }
    }
}




// match: 0x00DE38D0
void Asura_ServerNode_GS2Node::RenderDebugInfo()
{
    Asura_ServerNode_OrientedNode::RenderDebugInfo();
    if (!DebugTextPosOnScreen()) {
        return;
    }

    const unsigned int uColour = IsEntityActive() ? (IsAvailable() ? 0xFF00FF00u : 0xFFFF0000u) : 0xFFA0A0A0u;
    if (IsBaseOrDerivativeOf(AsuraEntityClass_GS2Attractor)) {
        Asura_Font_System::Print(GetDebugTextPos().x, GetDebugTextPos().y, 1.0f, uColour, 4100u, "GS2 Attractor: %u", GetGuid());
    } else {
        Asura_Font_System::Print(GetDebugTextPos().x, GetDebugTextPos().y, 1.0f, uColour, 4100u, "GS2 Node: %u", GetGuid());
    }
    GetDebugTextPos().y += Asura_Font_System::GetFontHeight();
}






// match: 0x00DE3AE0
Asura_Entity *Asura_ServerNode_GS2Node::Create(const unsigned int uGuid)
{
    return new Asura_ServerNode_GS2Node(AsuraEntityClass_GS2Node, uGuid);
}

















































































































































































// match: 0x00DE3B90
void Asura_ServerNode_GS2Node::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    Asura_ServerNode_OrientedNode::EnumerateProperties(xEnumerator);

    Asura_GuidAndUserData xGnT(999u, 2);
    xEnumerator.Enumerate(0x171B2721u, xGnT, 3u, 1u, "Occupier", "The first object to occupy this node.");
}







// match: 0x00DE3CE0
void Asura_ServerNode_GS2Node::GetDefaultBTName(Asura_String &xName)
{
    xName.MakeBlank();
    xName += "GS2 Node ";
    xName.Append(GetGuid(), "%u");
    xName += " BT";
}
