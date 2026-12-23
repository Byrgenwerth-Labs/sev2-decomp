#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Actor.h"

#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Interface.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/Axon_Gamescene_AStar.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Core/Axon_Brain.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Locations/OrientedNode/GameSceneNode/Asura_ServerNode_GS2Node.h"
#include "Entity/Locations/OrientedNode/GameSceneNode/AttractorNode/Asura_ServerNode_GS2Attractor.h"
#include "Entity/Locations/Spline/GameSceneSpline/Asura_ServerNode_GS2Spline.h"
#include "Entity/StaticMessages/BehaviourTrees/Axon_Msg_BT_Set_Behaviour_Tree.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Dont_Stop_At_Node.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Pathfind_To_Node.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Take_Link.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Use_Node.h"
#include "Physics/Asura_Physics_Object.h"
#include "Rendering/Asura_Font_System.h"


// data: 0x01A3AEFC
const char *Axon_Behaviour_GS2Actor::s_pszStateStrings[NUM_STATES] = {
    "UNSET",
    "MOVING_TO_ATTRACTOR",
    "AT_NODE",
    "ON_LINK",
    "FINISHED"
};





































// match: 0x017FAAE0
Axon_Behaviour_GS2Actor::Axon_Behaviour_GS2Actor(Axon_Brain &xBrain)
    : Axon_Behaviour(AXON_BEHAVIOUR_TYPE_GS2_ACTOR, xBrain), m_iState(UNSET), m_bLeaveNode(false), m_bTeleportToInitialNode(true), m_fRemainingTimeslice(0.0f), m_uInitialNodeGuid(ASURA_GUID_UNREGISTERED), m_uCurrentEntityGuid(ASURA_GUID_UNREGISTERED), m_uPendingBTHash(0u), m_bSkipNextNode(false), m_bSkipAllNodes(false) {
    GetBrain().RegisterGS2ActorBehaviour();
}
// match: 0x017FAC60
Axon_Behaviour_GS2Actor::~Axon_Behaviour_GS2Actor()
{
    GetBrain().DeregisterGS2ActorBehaviour();
}
// match: 0x017FAD00
bool Axon_Behaviour_GS2Actor::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_GS2_ACTOR) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}






















































// match: 0x017FAD80
void Axon_Behaviour_GS2Actor::AppendRoute(const Asura_LinkList<unsigned int> &xRoute)
{
    for (Asura_LinkList_ConstIt<unsigned int> xRouteIt(xRoute, NULL); !xRouteIt.Done(); xRouteIt.Next())
    {
        m_xRoute.Push_Back(*xRouteIt.GetCurrent());
    }
}



// match: 0x017FAE50
bool Axon_Behaviour_GS2Actor::FollowSurfaceTest(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, float &fDistanceToIntersection, Asura_Vector_3 &xSurfaceNormal)
{
    static const float s_fLOSDistance = 10.0f;
    static const unsigned int s_uFlagsToIgnore = 8;


    ASURA_ASSERT(( Asura_Maths::Abs( xDirection.Magnitude() - 1.0f ) < 0.001f ), "Axon_Behaviour_GS2Actor::FollowSurfaceTest - direction must be normalised");

    Asura_LOS_InputData xLOSInput(xOrigin - xDirection, xDirection, 0u, s_fLOSDistance, false, s_uFlagsToIgnore);
    const Asura_LOS_OutputData *pxLOSOutput = Asura_LOS::TestAgainstEnvironment(&xLOSInput);
    if (pxLOSOutput->m_bHitEnvironment)
    {
        fDistanceToIntersection = pxLOSOutput->m_fDistanceToIntersection - 1.0f;
        xSurfaceNormal = pxLOSOutput->m_xNormal;
        return true;
    }
    else
    {
        return false;
    }
}
// match: 0x017FBE60
static bool ExtractRouteLinks(const Asura_Collection_LinkedList<Asura_ConstReferenceWrapper<Asura_ServerEntity_Node> > &xInputRoute, Asura_LinkList<unsigned int> &xOutputRoute)
{
    for (Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_ConstReferenceWrapper<Asura_ServerEntity_Node> >, Asura_ConstReferenceWrapper<Asura_ServerEntity_Node>, Asura_CollectionNode_DoublyLinkedList_Base<Asura_ConstReferenceWrapper<Asura_ServerEntity_Node> > > xIter = xInputRoute.BeginIteration();
         xIter.IsIterating();
         xIter.Next())
    {
        const Asura_ServerEntity_Node &xSourceNode = xIter.GetData();
        xIter.Next();
        if (xIter.IsInvalid())
        {

            break;
        }
        const Asura_ServerEntity_Node &xTargetNode = xIter.GetData();
        xIter.Previous();

        bool bFound = false;
        for (unsigned int u = 0; u < xSourceNode.GetNumberLinks() && !bFound; u++)
        {
            const Asura_ServerEntity_Node *pxLinkNode = Asura_ServerEntity_Node::FindEntity(xSourceNode.GetLink(u));
            if (pxLinkNode != NULL && pxLinkNode->IsBaseOrDerivativeOf(AsuraEntityClass_Spline))
            {
                const Asura_ServerNode_Spline *pxLink = static_cast<const Asura_ServerNode_Spline *>(pxLinkNode);
                if (pxLink->GetTargetGuid() == xTargetNode.GetGuid())
                {
                    xOutputRoute.PushBack(pxLink->GetGuid());
                    bFound = true;
                }
            }
            else
            {
                return false;
            }
        }

        if (!bFound)
        {
            return false;
        }
    }

    return true;
}
// match: 0x017FB0F0
// stop: relocation CRC: ucIgnore scopes 27 and 71, ours 23 and 67; four more scopes before the asserts, no PDB block or line entry shows whose
bool Axon_Behaviour_GS2Actor::HandleMessage(const Asura_Message *pxMessage) {
    switch (pxMessage->GetMsgID())
    {



    case ASURA_MSG_AXON_GS2_ATTRACTOR_CANCEL:
    {
        if (m_iState == MOVING_TO_ATTRACTOR)
        {


            SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
        }
        else
        { // RULE-EXCEPTION: R17, compiled-out body: the target's $LN labels and scope numbers count this block

        }

        return true;
    }

    case ASURA_MSG_AXON_GS2_ATTRACTOR_PULSE:
    {

        const Axon_Msg_GS2_Attractor_Node_Pulse *const pxPulseMessage = static_cast<const Axon_Msg_GS2_Attractor_Node_Pulse *>(pxMessage->GetData());

        if (m_iState == UNSET)
        {


            SwitchToState(MOVING_TO_ATTRACTOR, pxPulseMessage->m_uAttractorGuid);
        }
        else
        { // RULE-EXCEPTION: R17, compiled-out body: the target's $LN labels and scope numbers count this block

        }

        return true;
    }

    case ASURA_MSG_AXON_GS2_DONT_STOP_AT_NODE:
    {
        const Axon_Msg_GS2_Dont_Stop_At_Node *pxDSANMsg = static_cast<const Axon_Msg_GS2_Dont_Stop_At_Node *>(pxMessage->GetData());

        switch (pxDSANMsg->GetNodeType())
        {


        case Axon_Msg_GS2_Dont_Stop_At_Node::NEXT_NODE:

            m_bSkipNextNode = true;
            break;




        case Axon_Msg_GS2_Dont_Stop_At_Node::ALL_NODES:

            m_bSkipAllNodes = true;
            break;





        case Axon_Msg_GS2_Dont_Stop_At_Node::SPECIFIC_NODE:

            if (pxDSANMsg->GetNodeGuid() != ASURA_GUID_UNREGISTERED)
            {
                m_xNodesToSkip.Push_Front(pxDSANMsg->GetNodeGuid());
            }
            break;




        case Axon_Msg_GS2_Dont_Stop_At_Node::CLEAR_SETTINGS:

            m_bSkipNextNode = false;
            m_bSkipAllNodes = false;
            m_xNodesToSkip.Clear();
            break;


        default:
            ASURA_ASSERT(false, "Axon_Behaviour_GS2Actor::HandleMessage - bad node type");
        }


        return true;
    }








    case ASURA_MSG_AXON_GS2_EXIT_GAMESCENE:
    {
        if (GetChild() && (GetChild()->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_GS2_NODE) || GetChild()->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_GS2_SPLINE)))
        {
            GetChild()->DoHandleMessage(pxMessage);
        }

        SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
        return true;
    }



    case ASURA_MSG_AXON_GS2_LEAVE_NODE:
    {
        m_bLeaveNode = m_iState == AT_NODE;

        return true;
    }

    case ASURA_MSG_AXON_GS2_PATHFIND_TO_NODE:
    {
        const Axon_Msg_GS2_Pathfind_To_Node *pxPTN = static_cast<const Axon_Msg_GS2_Pathfind_To_Node *>(pxMessage->GetData());







        m_xRoute.Clear();

        const Asura_ServerNode_GS2Node *pxCurrentNode = Asura_ServerNode_GS2Node::FindEntity(GetCurrentEntityGuid());
        const Asura_ServerNode_GS2Node *pxDestinationNode = Asura_ServerNode_GS2Node::FindEntity(pxPTN->GetDestinationNodeGuid());
        if (pxCurrentNode != NULL && pxDestinationNode != NULL)
        {
            Asura_EntityNodeAStar xAStarSearch;
            xAStarSearch.SetDestinationNode(*pxDestinationNode);
            Asura_Collection_LinkedList<Asura_ConstReferenceWrapper<Asura_ServerEntity_Node> > xRoute;
            if (xAStarSearch.Search(*pxCurrentNode, xRoute))
            {
                if (!ExtractRouteLinks(xRoute, m_xRoute))
                { // RULE-EXCEPTION: R17, compiled-out body: the target's $LN labels and scope numbers count this block

                }
            }
            else
            { // RULE-EXCEPTION: R17, compiled-out body: the target's $LN labels and scope numbers count this block

            }








        }
        else
        { // RULE-EXCEPTION: R17, compiled-out body: the target's $LN labels and scope numbers count this block

        }






        return true;
    }

    case ASURA_MSG_AXON_GS2_TAKE_LINK:
    {
        const Axon_Msg_GS2_Take_Link *pxTLMsg = static_cast<const Axon_Msg_GS2_Take_Link *>(pxMessage->GetData());



        m_xLinksToTake.Push_Front(pxTLMsg->GetLinkGuid());

        return true;
    }

    case ASURA_MSG_AXON_GS2_USE_NODE:
    {
        const Axon_Msg_GS2_Use_Node *pxUNMessage = static_cast<const Axon_Msg_GS2_Use_Node *>(pxMessage->GetData());
        if (pxUNMessage->GetNodeGuid() == m_uCurrentEntityGuid)
        { // RULE-EXCEPTION: R17, compiled-out body: the target jumps over the else block from an empty then-branch





        }
        else
        {
            Asura_ServerNode_GS2Node *pxTargetNode = Asura_ServerNode_GS2Node::FindEntity(pxUNMessage->GetNodeGuid());
            if (pxTargetNode != NULL)
            {






                if (pxUNMessage->GetTeleportToNode())
                {
                    Asura_Matrix_3x3 xOrientMatrix;
                    pxTargetNode->GetOrientation(xOrientMatrix);
                    GetBrain().TeleportTo(pxTargetNode->GetPosition(), xOrientMatrix, true);
                }
                SwitchToState(AT_NODE, pxUNMessage->GetNodeGuid());
            }
            else
            {
                ASURA_ASSERTF(false, "Axon_Behaviour_GS2Actor::HandleMessage - could not find node %u to teleport to.", pxUNMessage->GetNodeGuid());





                SetInError(true);
                SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
            }
        }

        return true;
    }

    case ASURA_MSG_AXON_SET_BEHAVIOUR_TREE:
    {


        const Axon_Msg_BT_Set_Behaviour_Tree *pxSBTMessage = static_cast<const Axon_Msg_BT_Set_Behaviour_Tree *>(pxMessage->GetData());






        Axon_BehaviourTree *pxBT = Axon_BehaviourTree_System::GetBT(pxSBTMessage->GetBTHashID());
        if (pxBT == NULL || !pxBT->GetRootNode())
        {



            return true;
        }


        Axon_Behaviour *pxChild = GetChild();
        if (pxChild != NULL && (pxChild->IsFinished() || pxChild->DoCanBeTerminated()))
        {
            UnlinkChild(pxChild);
            GetBrain().DestroyBehaviour(pxChild);
            pxChild = NULL;
        }

        if (pxChild == NULL)
        {
            bool bOk = true;
            pxChild = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), pxBT->GetHashID(), bOk);
            if (pxChild != NULL && bOk)
            {
                LinkChild(pxChild);


                if (!pxChild->Activate())
                {
                    UnlinkChild(pxChild);
                    GetBrain().DestroyBehaviour(pxChild);
                    pxChild = NULL;
                }
            }
            else
            {
                GetBrain().DestroyBehaviour(pxChild);
                pxChild = NULL;
            }

            if (pxChild == NULL)
            {



                SetInError(true);
                SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
            }
        }
        else
        {




            pxChild->DoRequestTerminate();
            m_uPendingBTHash = pxSBTMessage->GetBTHashID();
        }

        return true;
    }

    default:
    {
        return PARENT::HandleMessage(pxMessage);
    }
    }
}
// match: 0x017FC060
void Axon_Behaviour_GS2Actor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<6> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION) || xReadHelper.GetVersion() < 6u)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_GS2Actor::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read<int>(6u, m_iState);
    xReadHelper.Read<bool>(6u, m_bLeaveNode);
    xReadHelper.Read<bool>(11u, m_bTeleportToInitialNode);
    xReadHelper.ReadOld<unsigned int>(6u, 7u, m_uInitialNodeGuid);
    xReadHelper.Read<unsigned int>(10u, m_uInitialNodeGuid);
    xReadHelper.Read<unsigned int>(6u, m_uCurrentEntityGuid);
    xReadHelper.Read<unsigned int>(12u, m_uPendingBTHash);


    xReadHelper.SkipOld(6u, 8u, 4u);
    xReadHelper.SkipOld(6u, 8u, 4u);
    xReadHelper.SkipOld(6u, 8u, 4u);
    xReadHelper.SkipOld(6u, 8u, 4u);

    unsigned int uNumLinksToTake;
    xReadHelper.Read<unsigned int>(6u, uNumLinksToTake, 0u);
    for (unsigned int u = 0; u < uNumLinksToTake; u++)
    {
        unsigned int uLinkToTake;
        xReadHelper.Read<unsigned int>(6u, uLinkToTake);
        m_xLinksToTake.Push_Back(uLinkToTake);
    }

    xReadHelper.Read<bool>(6u, m_bSkipNextNode);
    xReadHelper.Read<bool>(6u, m_bSkipAllNodes);

    unsigned int uNumNodesToSkip;
    xReadHelper.Read<unsigned int>(6u, uNumNodesToSkip, 0u);
    for (unsigned int u = 0; u < uNumNodesToSkip; u++)
    {
        unsigned int uNodeToSkip;
        xReadHelper.Read<unsigned int>(6u, uNodeToSkip);
        m_xNodesToSkip.Push_Back(uNodeToSkip);
    }

    unsigned int uRouteLength;
    xReadHelper.Read<unsigned int>(6u, uRouteLength, 0u);
    for (unsigned int u = 0; u < uRouteLength; u++)
    {
        unsigned int uLinkGuid;
        xReadHelper.Read<unsigned int>(6u, uLinkGuid);
        m_xRoute.Push_Back(uLinkGuid);
    }
}
// match: 0x017FC4A0
void Axon_Behaviour_GS2Actor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_iState;
    xStream << m_bLeaveNode;
    xStream << m_bTeleportToInitialNode;
    xStream << m_uInitialNodeGuid;
    xStream << m_uCurrentEntityGuid;
    xStream << m_uPendingBTHash;

    const unsigned int uNumLinksToTake = m_xLinksToTake.Size();
    xStream << uNumLinksToTake;
    for (Asura_LinkList_ConstIt<unsigned int> xIt(m_xLinksToTake, NULL); !xIt.Done(); xIt.Next())
    {
        xStream << *xIt.GetCurrent();
    }

    xStream << m_bSkipNextNode;
    xStream << m_bSkipAllNodes;

    const unsigned int uNumNodesToSkip = m_xNodesToSkip.Size();
    xStream << uNumNodesToSkip;
    for (Asura_LinkList_ConstIt<unsigned int> xIt(m_xNodesToSkip, NULL); !xIt.Done(); xIt.Next())
    {
        xStream << *xIt.GetCurrent();
    }

    const unsigned int uRouteLength = m_xRoute.Size();
    xStream << uRouteLength;
    for (Asura_LinkList_ConstIt<unsigned int> xIt(m_xRoute, NULL); !xIt.Done(); xIt.Next())
    {
        xStream << *xIt.GetCurrent();
    }
}
// match: 0x017FC750
bool Axon_Behaviour_GS2Actor::Activate()
{
    const bool bParentOk = PARENT::Activate();

    GetBrain().PushOwnerPhysicsObjectType(ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);


    if (m_uInitialNodeGuid != ASURA_GUID_UNREGISTERED)
    {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_GS2_USE_NODE, sizeof(Axon_Msg_GS2_Use_Node), 0, NULL);
        if (pxMessage != NULL)
        {
            Axon_Msg_GS2_Use_Node *pxUNData = static_cast<Axon_Msg_GS2_Use_Node *>(pxMessage->GetData());
            pxUNData->SetNodeGuid(m_uInitialNodeGuid);
            pxUNData->SetTeleportToNode(m_bTeleportToInitialNode);
            DoHandleMessage(pxMessage);
            Asura_Network::DestroyMessage(pxMessage);
        }
        else
        {
            SetInError(true);
        }


        m_uInitialNodeGuid = ASURA_GUID_UNREGISTERED;
    }

    return bParentOk;
}
// match: 0x017FC920
void Axon_Behaviour_GS2Actor::Deactivate()
{
    SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);

    GetBrain().PopOwnerPhysicsObjectType();
    GetBrain().EnableOwnerPhysicsCollisions(true);

    m_uCurrentEntityGuid = ASURA_GUID_UNREGISTERED;

    PARENT::Deactivate();
}
// match: 0x017FCA10
void Axon_Behaviour_GS2Actor::PerFrameUpdate(const float fTimeslice)
{
    PARENT::PerFrameUpdate(fTimeslice);

    if (IsInError() || fTimeslice == 0.0f) { return; }



    int iOldState = 0;
    do {

        iOldState = m_iState;

        switch (m_iState)
        {
        case MOVING_TO_ATTRACTOR: UpdateStateMovingToAttractor(); break;
        case AT_NODE: UpdateStateAtNode(); break;
        case ON_LINK: UpdateStateOnLink(); break;
        }









        if (iOldState != m_iState && GetChild())
        {
            GetChild()->DoPerFrameUpdate(m_fRemainingTimeslice);
            m_fRemainingTimeslice = 0.0f;
        }
    } while (iOldState != m_iState);
}
// match: 0x017FCB70
Axon_Behaviour_GS2Actor::LinkChoiceResult Axon_Behaviour_GS2Actor::ChooseLinkToTake(const unsigned int uSourceNodeGuid, unsigned int &uLinkGuid)
{
    uLinkGuid = ASURA_GUID_UNREGISTERED;

    Asura_ServerNode_GS2Node *pxSourceNode = Asura_ServerNode_GS2Node::FindEntity(uSourceNodeGuid);
    if (pxSourceNode == NULL) return LCR_ERROR;
    if (!pxSourceNode->GetNumberLinks()) return LCR_NO_LINKS_EXIST;







    if (m_xRoute.Size() > 0)
    {

        const unsigned int uRouteLink = m_xRoute.Front()->Data();
        for (unsigned int u = 0; u < pxSourceNode->GetNumberLinks(); u++)
        {
            const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
            if (pxLink->GetGuid() == uRouteLink && pxLink->IsAvailable())
            {
                uLinkGuid = uRouteLink;
                IncrementAlongRoute();
                return LCR_LINK_CHOSEN;
            }
        }


        m_xRoute.Clear();
    }

    if (m_xLinksToTake.Size() > 0)
    {

        for (Asura_LinkList_ConstIt<unsigned int> xIt(m_xLinksToTake, NULL); !xIt.Done(); xIt.Next())
        {
            const unsigned int uLinkToTake = *xIt.GetCurrent();

            for (unsigned int u = 0; u < pxSourceNode->GetNumberLinks(); u++)
            {
                const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
                if (pxLink->GetGuid() == uLinkToTake && pxLink->IsAvailable())
                {
                    uLinkGuid = uLinkToTake;

                    m_xLinksToTake.Remove(uLinkToTake);
                    return LCR_LINK_CHOSEN;
                }
            }
        }
    }


    unsigned int uNumAvailableLinks = 0;
    for (unsigned int u = 0; u < pxSourceNode->GetNumberLinks(); u++)
    {
        const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
        if (pxLink != NULL && pxLink->IsValid() && pxLink->IsEntityActive())
        {
            uNumAvailableLinks++;
        }
    }
    if (uNumAvailableLinks == 0) return LCR_NO_LINKS_AVAILABLE;

    if (pxSourceNode->ShouldUseLinkWeights())
    {

        float fTotalWeighting = 0.0f;
        for (unsigned int u = 0; u < pxSourceNode->GetNumberLinks(); u++)
        {
            const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
            if (pxLink != NULL && pxLink->IsValid() && pxLink->IsEntityActive())
            {
                fTotalWeighting += pxSourceNode->GetLinkWeight(u);
            }
        }

        if (fTotalWeighting > 0.0f)
        {
            const float fRandomWeight = Asura_Random::GetFloat(0.0f, fTotalWeighting);
            float fCumulativeWeighting = 0.0f;
            for (unsigned int u = 0; u < pxSourceNode->GetNumberLinks(); u++)
            {
                const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
                if (pxLink != NULL && pxLink->IsValid() && pxLink->IsEntityActive())
                {
                    fCumulativeWeighting += pxSourceNode->GetLinkWeight(u);
                    if (fCumulativeWeighting >= fRandomWeight)
                    {
                        uLinkGuid = pxLink->GetGuid();
                        return LCR_LINK_CHOSEN;
                    }
                }
            }
        }
    }


    const unsigned int uRandomLink = Asura_Random::GetIntU(0, uNumAvailableLinks - 1);
    uNumAvailableLinks = 0;
    for (unsigned int u = 0; u < pxSourceNode->GetNumberLinks(); u++)
    {
        const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
        if (pxLink != NULL && pxLink->IsValid() && pxLink->IsEntityActive())
        {
            if (uNumAvailableLinks == uRandomLink)
            {
                uLinkGuid = pxLink->GetGuid();
                return LCR_LINK_CHOSEN;
            }
            uNumAvailableLinks++;
        }
    }


    return LCR_ERROR;
}
// match: 0x017FD290
void Axon_Behaviour_GS2Actor::UpdateStateMovingToAttractor()
{
    Axon_Behaviour *pxChild = GetChild();
    if (pxChild == NULL)
    {


        SetInError(true);
        SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
    }
    else if (pxChild->IsFinished())
    {
        if (pxChild->IsInError())
        {


            SetInError(true);
            SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
        }
        else
        {


            Axon_Behaviour_GS2Interface *pxInterface = GetInterface(pxChild);
            if (pxInterface != NULL)
            {
                if (pxInterface->ShouldExitGamescene())
                {
                    SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
                }
                else
                {
                    m_fRemainingTimeslice = pxInterface->GetRemainingTimeslice();

                    SwitchToState(AT_NODE, GetCurrentEntityGuid());
                }
            }
            else
            {

                SwitchToState(AT_NODE, GetCurrentEntityGuid());
            }
        }
    }
    else if (m_uPendingBTHash)
    {
        if (pxChild->DoCanBeTerminated())
        {



            Axon_BehaviourTree *pxBT = Axon_BehaviourTree_System::GetBT(m_uPendingBTHash);
            if (pxBT != NULL && pxBT->GetRootNode())
            {
                pxChild = GetChild();
                UnlinkChild(pxChild);
                GetBrain().DestroyBehaviour(pxChild);
                pxChild = NULL;

                bool bOk = true;
                pxChild = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), pxBT->GetHashID(), bOk);
                if (pxChild != NULL && bOk)
                {
                    LinkChild(pxChild);


                    if (!pxChild->Activate())
                    {
                        UnlinkChild(pxChild);
                        GetBrain().DestroyBehaviour(pxChild);
                        pxChild = NULL;
                    }
                }
                else
                {
                    GetBrain().DestroyBehaviour(pxChild);
                    pxChild = NULL;
                }

                if (pxChild == NULL)
                {

                    SetInError(true);
                    SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
                }
            }
            else
            { // RULE-EXCEPTION: R17, compiled-out body: the target's $LN labels count this block

            }
        }
        else
        {
            pxChild->DoRequestTerminate();
        }
    }
}
// match: 0x017FD600
void Axon_Behaviour_GS2Actor::UpdateStateAtNode()
{
    bool bLeaveNode = false;

    Axon_Behaviour *pxChild = GetChild();
    if (pxChild != NULL)
    {
        if (pxChild->IsFinished())
        {
            if (pxChild->IsInError())
            {


                SetInError(true);
                SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
            }
            else
            {

                bLeaveNode = true;
            }
        }
        else if (m_bLeaveNode)
        {
            if (pxChild->DoCanBeTerminated())
            {

                bLeaveNode = true;
            }
            else
            {
                pxChild->DoRequestTerminate();
            }
        }
    }
    else
    {

        bLeaveNode = true;
    }

    if (bLeaveNode)
    {

        bool bUseDefaultLinkProcessing = false;

        Axon_Behaviour_GS2Interface *pxInterface = pxChild ? GetInterface(pxChild) : NULL;
        if (pxInterface != NULL)
        {
            m_fRemainingTimeslice = pxInterface->GetRemainingTimeslice();

            if (pxInterface->ShouldExitGamescene())
            {
                SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
            }
            else if (pxInterface->HasNextGuidControl())
            {
                const unsigned int uNextLink = pxInterface->GetNextGamesceneEntityGuid();
                if (uNextLink != ASURA_GUID_UNREGISTERED)
                {
                    SwitchToState(ON_LINK, uNextLink);
                }
                else
                { // RULE-EXCEPTION: R17, compiled-out body: the target's $LN labels count this block

                }
            }
            else
            {
                bUseDefaultLinkProcessing = true;
            }
        }
        else
        {
            bUseDefaultLinkProcessing = true;
        }

        if (bUseDefaultLinkProcessing)
        {
            unsigned int uNextLink = ASURA_GUID_UNREGISTERED;
            LinkChoiceResult eResult = ChooseLinkToTake(GetCurrentEntityGuid(), uNextLink);
            switch (eResult)
            {
            case LCR_LINK_CHOSEN:
                SwitchToState(ON_LINK, uNextLink);
                break;


            case LCR_NO_LINKS_AVAILABLE:
                break;


            default:

                SetInError(true);

            case LCR_NO_LINKS_EXIST:
                SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
            }

        }
    }

    else if (m_uPendingBTHash && !m_bLeaveNode)
    {
        if (pxChild->DoCanBeTerminated())
        {



            Axon_BehaviourTree *pxBT = Axon_BehaviourTree_System::GetBT(m_uPendingBTHash);
            if (pxBT != NULL && pxBT->GetRootNode())
            {
                pxChild = GetChild();
                UnlinkChild(pxChild);
                GetBrain().DestroyBehaviour(pxChild);
                pxChild = NULL;

                bool bOk = true;
                pxChild = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), pxBT->GetHashID(), bOk);
                if (pxChild != NULL && bOk)
                {
                    LinkChild(pxChild);


                    if (!pxChild->Activate())
                    {
                        UnlinkChild(pxChild);
                        GetBrain().DestroyBehaviour(pxChild);
                        pxChild = NULL;
                    }
                }
                else
                {
                    GetBrain().DestroyBehaviour(pxChild);
                    pxChild = NULL;
                }

                if (pxChild == NULL)
                {

                    SetInError(true);
                    SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
                }
            }
            else
            { // RULE-EXCEPTION: R17, compiled-out body: the target's $LN labels count this block

            }
        }
        else
        {
            pxChild->DoRequestTerminate();
        }
    }
}
// match: 0x017FDAE0
void Axon_Behaviour_GS2Actor::UpdateStateOnLink()
{
    const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(GetCurrentEntityGuid());

    Axon_Behaviour *pxChild = GetChild();
    if (pxChild == NULL || pxLink == NULL)
    {


        SetInError(true);
        SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
    }
    else if (pxChild->IsFinished())
    {
        if (pxChild->IsInError())
        {


            SetInError(true);
            SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
        }
        else
        {



            Axon_Behaviour_GS2Interface *pxInterface = GetInterface(pxChild);
            if (pxInterface != NULL)
            {
                if (pxInterface->ShouldExitGamescene())
                {
                    SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
                }
                else
                {

                    m_fRemainingTimeslice = pxInterface->GetRemainingTimeslice();
                    SwitchToState(AT_NODE, pxLink->GetTargetGuid());
                }
            }
            else
            {

                SwitchToState(AT_NODE, pxLink->GetTargetGuid());
            }
        }
    }
    else if (m_uPendingBTHash)
    {
        if (pxChild->DoCanBeTerminated())
        {



            Axon_BehaviourTree *pxBT = Axon_BehaviourTree_System::GetBT(m_uPendingBTHash);
            if (pxBT != NULL && pxBT->GetRootNode())
            {
                UnlinkChild(pxChild);
                GetBrain().DestroyBehaviour(pxChild);
                pxChild = NULL;

                bool bOk = true;
                pxChild = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), pxBT->GetHashID(), bOk);
                if (pxChild != NULL && bOk)
                {
                    LinkChild(pxChild);


                    if (!pxChild->Activate())
                    {
                        UnlinkChild(pxChild);
                        GetBrain().DestroyBehaviour(pxChild);
                        pxChild = NULL;
                    }
                }
                else
                {
                    GetBrain().DestroyBehaviour(pxChild);
                    pxChild = NULL;
                }

                if (pxChild == NULL)
                {

                    SetInError(true);
                    SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
                }
            }
            else
            { // RULE-EXCEPTION: R17, compiled-out body: the target's $LN labels count this block

            }
        }
        else
        {
            pxChild->DoRequestTerminate();
        }
    }
}
// match: 0x017FDE60
void Axon_Behaviour_GS2Actor::SwitchToState(const int iNextState, const unsigned int uNextEntityGuid)
{
    ExitState(m_iState);
    m_iState = iNextState;
    EnterState(m_iState, uNextEntityGuid);
}
// match: 0x017FDF10
void Axon_Behaviour_GS2Actor::EnterState(const int iState, const unsigned int uNextEntityGuid)
{
    switch (iState)
    {


    case MOVING_TO_ATTRACTOR:
    {
        bool bOk = false;

        Asura_ServerNode_GS2Attractor *pxTargetAttractor = Asura_ServerNode_GS2Attractor::FindEntity(uNextEntityGuid, true);
        m_uCurrentEntityGuid = uNextEntityGuid;
        if (pxTargetAttractor != NULL)
        {

            pxTargetAttractor->SetAttractedGuid(GetBrain().GetOwnerGuid());
            pxTargetAttractor->IncPendingCount();



            Axon_BehaviourTree *pxBT = pxTargetAttractor->GetEnRouteBT();
            if (pxBT != NULL)
            {
                bool bCreatedOk = true;
                Axon_Behaviour *pxNewChild = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), pxBT->GetHashID(), bCreatedOk);
                if (pxNewChild != NULL && bCreatedOk)
                {
                    LinkChild(pxNewChild);


                    if (pxNewChild->Activate())
                    {
                        bOk = true;
                    }
                    else
                    {
                        UnlinkChild(pxNewChild);
                        GetBrain().DestroyBehaviour(pxNewChild);
                    }
                }
                else
                {
                    GetBrain().DestroyBehaviour(pxNewChild);
                }
            }
        }
        else
        { // RULE-EXCEPTION: R17, compiled-out body: the target's $LN labels count this block

        }

        if (!bOk)
        {

            SetInError(true);
            SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
        }

        break;
    }



    case AT_NODE:
    {
        bool bOk = true;

        Asura_ServerNode_GS2Node *pxTargetNode = Asura_ServerNode_GS2Node::FindEntity(uNextEntityGuid);
        m_uCurrentEntityGuid = uNextEntityGuid;
        if (pxTargetNode != NULL)
        {
            pxTargetNode->EnterNode(GetBrain().GetOwnerGuid());

            if (!m_bSkipNextNode && !m_bSkipAllNodes && !m_xNodesToSkip.Find(m_uCurrentEntityGuid))
            {


                Axon_BehaviourTree *pxBT = pxTargetNode->GetBT();
                if (pxBT != NULL && pxBT->GetRootNode())
                {
                    Axon_Behaviour *pxNewChild = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), pxBT->GetHashID(), bOk);
                    if (pxNewChild != NULL && bOk)
                    {
                        LinkChild(pxNewChild);


                        if (!pxNewChild->Activate())
                        {
                            UnlinkChild(pxNewChild);
                            GetBrain().DestroyBehaviour(pxNewChild);
                            bOk = false;
                        }
                    }
                    else
                    {
                        GetBrain().DestroyBehaviour(pxNewChild);
                    }
                }
            }
        }
        else
        {

            bOk = false;
        }

        if (!bOk)
        {

            SetInError(true);
            SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
        }

        break;
    }



    case ON_LINK:
    {
        bool bOk = false;

        Asura_ServerNode_GS2Spline *pxTargetSpline = Asura_ServerNode_GS2Spline::FindEntity(uNextEntityGuid);
        Asura_ServerNode_GS2Node *pxTargetNode = pxTargetSpline ? Asura_ServerNode_GS2Node::FindEntity(pxTargetSpline->GetTargetGuid()) : NULL;
        m_uCurrentEntityGuid = uNextEntityGuid;
        if (pxTargetSpline != NULL && pxTargetNode != NULL)
        {

            pxTargetSpline->EnterSpline(GetBrain().GetOwnerGuid());
            pxTargetNode->IncPendingCount();



            Axon_BehaviourTree *pxBT = pxTargetSpline->GetBT();
            if (pxBT != NULL)
            {
                bool bCreatedOk = true;
                Axon_Behaviour *pxNewChild = GetBrain().CreateAndInitialiseBehaviourTree(pxBT->GetRootNode(), pxBT->GetHashID(), bCreatedOk);
                if (pxNewChild != NULL && bCreatedOk)
                {
                    LinkChild(pxNewChild);


                    if (pxNewChild->Activate())
                    {
                        bOk = true;
                    }
                    else
                    {
                        UnlinkChild(pxNewChild);
                        GetBrain().DestroyBehaviour(pxNewChild);
                    }
                }
                else
                {
                    GetBrain().DestroyBehaviour(pxNewChild);
                }
            }
        }
        else
        { // RULE-EXCEPTION: R17, compiled-out body: the target's $LN labels count this block

        }

        if (!bOk)
        {

            SetInError(true);
            SwitchToState(FINISHED, ASURA_GUID_UNREGISTERED);
        }

        break;
    }



    case FINISHED:
    {
        m_uCurrentEntityGuid = ASURA_GUID_UNREGISTERED;
        SetFinished(true);
        break;
    }
    default:
        break;
    }






}
// match: 0x017FE690
void Axon_Behaviour_GS2Actor::ExitState(const int iState)
{
    switch (iState)
    {


    case MOVING_TO_ATTRACTOR:
    {
        Asura_ServerNode_GS2Attractor *pxCurrentAttractor = Asura_ServerNode_GS2Attractor::FindEntity(m_uCurrentEntityGuid, true);
        if (pxCurrentAttractor != NULL)
        {
            pxCurrentAttractor->StopAttractingMe(GetBrain().GetOwnerGuid());
            pxCurrentAttractor->DecPendingCount();
        }

        DestroyAllChildren();
        break;
    }


    case AT_NODE:
    {

        m_bLeaveNode = false;
        m_bSkipNextNode = false;

        Asura_ServerNode_GS2Node *pxCurrentNode = Asura_ServerNode_GS2Node::FindEntity(m_uCurrentEntityGuid);
        if (pxCurrentNode != NULL)
        {
            pxCurrentNode->ExitNode(GetBrain().GetOwnerGuid());
        }

        DestroyAllChildren();
        break;
    }



    case ON_LINK:
    {
        Asura_ServerNode_GS2Spline *pxCurrentSpline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentEntityGuid);
        if (pxCurrentSpline != NULL)
        {
            pxCurrentSpline->ExitSpline(GetBrain().GetOwnerGuid());

            Asura_ServerNode_GS2Node *pxTargetNode = Asura_ServerNode_GS2Node::FindEntity(pxCurrentSpline->GetTargetGuid());
            if (pxTargetNode != NULL)
            {
                pxTargetNode->DecPendingCount();
            }
        }

        DestroyAllChildren();
        break;
    }



    case FINISHED:
    {
        SetFinished(false);
        break;
    }
    default:
        break;
    }






}
// match: 0x017FE950
Axon_Behaviour_GS2Interface *Axon_Behaviour_GS2Actor::GetInterface(Axon_Behaviour *pxBehaviour)
{
    if (pxBehaviour->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_GS2_INTERFACE))
    {
        return static_cast<Axon_Behaviour_GS2Interface *>(pxBehaviour);
    }
    else
    {
        return NULL;
    }
}










// match: 0x017FE9D0
const char *Axon_Behaviour_GS2Actor::GetStateString() const
{
    return s_pszStateStrings[m_iState];
}


// match: 0x017FEA20
void Axon_Behaviour_GS2Actor::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);

    switch (GetCurrentState())
    {
    case MOVING_TO_ATTRACTOR:
    case AT_NODE:
    case ON_LINK:


        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), ASURA_TEXTFORMAT_LEFTJUSTIFIED | ASURA_TEXTFORMAT_FORMATSTRING, "GS2 Actor: %s - %d", GetStateString(), GetCurrentEntityGuid());
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;

        break;




    default:

        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), ASURA_TEXTFORMAT_LEFTJUSTIFIED | ASURA_TEXTFORMAT_FORMATSTRING, "GS2 Actor: %s", GetStateString());
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
    }


}
