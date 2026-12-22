#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement_Traversal.h"
#include "AI/Asura_AI_Navigation.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Actor.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Camera/Asura_Camera.h"
#include "Core/Axon_Brain.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/Locations/OrientedNode/GamesceneNode/Asura_ServerNode_GS2Node.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Use_Node.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"


































// match: 0x01810CD0
// Axon_LinkTraverser::GetBrain
Axon_Brain &Axon_LinkTraverser::GetBrain() const
{
    return GetMovement().GetBrain();
}










// match: 0x01810D30
// Axon_LinkTraverser_Standard::Axon_LinkTraverser_Standard
Axon_LinkTraverser_Standard::Axon_LinkTraverser_Standard()
    : PARENT(1u), m_fStuckDetectionScore(0.0f), m_fDistanceToPathEnd(LargeFloat), m_xNearestPointOnPath(Asura_Maths::ZeroVector3), m_xFollowPoint(Asura_Maths::ZeroVector3), m_xVelocity(Asura_Maths::ZeroVector3)
{
}
// match: 0x01810E70
void Axon_LinkTraverser_Standard::Start()
{
    Axon_LinkTraverser::Start();

    if (!GetMovement().GetCurrentPathPoint()) {





        return;
    }


    m_fStuckDetectionScore = 0.0f;
    m_fDistanceToPathEnd = LargeFloat;
    m_xNearestPointOnPath = Asura_Maths::ZeroVector3;
    m_xFollowPoint = Asura_Maths::ZeroVector3;
    m_xVelocity = Asura_Maths::ZeroVector3;


    UpdateNearestPointOnPath();
    UpdateFollowPoint();
    CalculateVelocity();
    ApplyVelocity();
}
// match: 0x01810FA0
void Axon_LinkTraverser_Standard::UpdateStuckDetection(const float fTimeslice)
{
    static float dbg_fTriggerStuckScore = 2.0f;
    static float dbg_fMinimumVelocityForStuckDetection = 1.0f;






    const float fToPathEnd = Asura_Navigation::GetPathLengthAfter(GetMovement().GetCurrentPathPoint(), m_xNearestPointOnPath);
    Asura_Vector_3 xAnimVelocity(Asura_Maths::ZeroVector3);
    float fVelocityMagnitude = 5.0f;
    if (GetMovement().GetBrain().GetAnimVelocity(xAnimVelocity)) {

        fVelocityMagnitude = xAnimVelocity.Magnitude();
    }

    if (m_fDistanceToPathEnd > fToPathEnd || dbg_fMinimumVelocityForStuckDetection > fVelocityMagnitude) {

        m_fDistanceToPathEnd = fToPathEnd;
        m_fStuckDetectionScore = 0.0f;

        return;
    } else { } // RULE-EXCEPTION: R17, the original's empty else (no line entry at L121); without it match.exe --diff gives CRC, $LN base +1
    m_fStuckDetectionScore += fTimeslice;
    if (m_fStuckDetectionScore > dbg_fTriggerStuckScore) {

        SetStuck(true);
    }

}
// match: 0x01811260
void Axon_LinkTraverser_Standard::PerFrameUpdate(const float fTimeslice)
{
    Axon_LinkTraverser::PerFrameUpdate(fTimeslice);

    UpdateNearestPointOnPath();

    UpdateStuckDetection(fTimeslice);
    if (IsStuck()) {

        return;
    }

    UpdateFollowPoint();


    CalculateVelocity();
    ApplyVelocity();
}

// match: 0x01811350
void Axon_LinkTraverser_Standard::RenderDebugInfo(Asura_Vector_2 &xTextPos) const
{
    Axon_LinkTraverser::RenderDebugInfo(xTextPos);

    if (m_xNearestPointOnPath == Asura_Maths::ZeroVector3) {


        return;
    }




    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, 0xFFFFFFFF, 0x1002u, "Standard Link Traverser: to path end %f, stuck score %f", m_fDistanceToPathEnd, m_fStuckDetectionScore);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;

    Asura_Vector_3 xOutputPos(m_xNearestPointOnPath);
    if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xOutputPos, true) && xOutputPos.z > 0.0f) {

        Asura_DebugLineRender::AddSphere(m_xNearestPointOnPath, 0.3f, 0xFFFFFFFF, 3u, 2u);

        Asura_Font_System::Print(xOutputPos.x, xOutputPos.y, 0.5f, 0xFFFFFFFF, 4u, "Path Position");
    }

    xOutputPos = m_xFollowPoint;
    if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xOutputPos, true) && xOutputPos.z > 0.0f) {

        Asura_DebugLineRender::AddSphere(m_xFollowPoint, 0.3f, 0xFFFFFFFF, 3u, 2u);

        Asura_Font_System::Print(xOutputPos.x, xOutputPos.y, 0.5f, 0xFFFFFFFF, 4u, "Follow Point");
    }

    Asura_Vector_3 xEyesPos;
    GetBrain().GetPosition(xEyesPos, 0x5A3E701);
    Asura_DebugLineRender::AddLine(xEyesPos, xEyesPos + m_xVelocity, 0xFFFF0000);
}











































// match: 0x01811660
void Axon_LinkTraverser_Standard::UpdateNearestPointOnPath()
{
    const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPointElt = GetMovement().GetCurrentPathPoint();

    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);
    bool bIsDestination;

    Asura_Navigation::UpdateNearestPositionOnPath(pxPathPointElt, xOwnerPosition, 0.0f, m_xNearestPointOnPath, bIsDestination, NULL);

    if (pxPathPointElt != GetMovement().GetCurrentPathPoint()) {

        GetMovement().SetCurrentPathPoint(pxPathPointElt);
    }
}
// match: 0x018117F0
void Axon_LinkTraverser_Standard::UpdateFollowPoint()
{
    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);
    Asura_Matrix_3x3 xOwnerOrientation;
    GetBrain().GetOrientation(xOwnerOrientation);
    bool bAtDestination;

    Asura_Vector_3 xFollowPoint(Asura_Maths::ZeroVector3);
    const Asura_ListElt<Asura_Navigation::PathPoint> *pxFollowPathPoint = NULL;






    Asura_Navigation::GetNearestPositionOnPath(GetMovement().GetCurrentPathPoint(), xOwnerPosition, xOwnerOrientation, GetBrain().GetLookAheadDistance(), xFollowPoint, bAtDestination, &pxFollowPathPoint);

    float fLength;
    fLength = Asura_Navigation::GetPathLengthAfter(pxFollowPathPoint, xFollowPoint);
    if (m_fDistanceToPathEnd >= fLength) {

        m_xFollowPoint = xFollowPoint;

    } else {

        pxFollowPathPoint = GetMovement().GetCurrentPathPoint();
    }

    bool bFollowPointOK;
    bFollowPointOK = CanTraverseFromCurrentPathPointToFollowPoint(pxFollowPathPoint);
    if (!bFollowPointOK) {


        if (GetMovement().GetCurrentPathPoint() && GetMovement().GetCurrentPathPoint()->Next()) {

            m_xFollowPoint = GetMovement().GetCurrentPathPoint()->Next()->Data().m_xPosition;

            return;
        } else { } // RULE-EXCEPTION: R17, the original's empty else (no line entry at L285); without it match.exe --diff gives CRC, $LN base +1
        m_xFollowPoint = xOwnerPosition;
    }

}
// match: 0x01811B20
void Axon_LinkTraverser_Standard::CalculateVelocity()
{
    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);
    m_xVelocity = m_xFollowPoint - xOwnerPosition;
    m_xVelocity.Normalise();
}
// match: 0x01811C30
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Axon_LinkTraverser_Standard::ApplyVelocity() {
    GetBrain().SetVelocity(m_xVelocity, Axon_Brain::SetParams(false, 1u));

    if (m_xVelocity.Magnitude() > 0.00001f) {

        Asura_Matrix_3x3 xOrientM;
        GetBrain().GetOrientation(xOrientM);
        Asura_Vector_3 xPlaneVelocity;
        Asura_Maths::ResolveToPlane<Asura_Vector_3>(-xOrientM.GetColumn1(), m_xVelocity, xPlaneVelocity);
        GetBrain().SetOrientation(xPlaneVelocity, Axon_Brain::SetParams(false, 1u));

        GetBrain().SetLookDirection(m_xVelocity, Axon_Brain::SetParams(false, 1u));
    }
}
// match: 0x01811E70
bool Axon_LinkTraverser_Standard::IsValidLinkToTraverse(const Asura_AI_NavConnection *pxLink)
{
    if (pxLink != NULL) {



        return (pxLink->GetFlags() & 0xff) == 0;
    }

    return false;
}
// match: 0x01811EE0
bool Axon_LinkTraverser_Standard::IsValidPathPointToTraverse(const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPoint)
{
    if (pxPathPoint != NULL) {

        const Asura_Navigation::PathPoint &xPP = pxPathPoint->Data();
        if (!(xPP.m_ucFlags & Asura_Navigation::PathPoint::WAYPOINT_POINT)) return true;
        Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(xPP.m_usWPID);
        if (pxWaypoint != NULL && (pxWaypoint->GetFlags() & 0xff) == 0) return true;

    }
    return false;
}
// match: 0x01811F90
bool Axon_LinkTraverser_Standard::CanTraverseFromCurrentPathPointToFollowPoint(const Asura_ListElt<Asura_Navigation::PathPoint> *pxFollowPathPoint)
{
    const Asura_ListElt<Asura_Navigation::PathPoint> *pxTestPoint = GetMovement().GetCurrentPathPoint();
    while (pxTestPoint != pxFollowPathPoint && pxTestPoint->Next()) {

        if (!IsValidPathPointToTraverse(pxTestPoint) || !IsValidPathPointToTraverse(pxTestPoint->Next())) {

            return false;
        }
        if (pxTestPoint->Data().m_usWPID != pxTestPoint->Next()->Data().m_usWPID) {
            const Asura_AI_NavConnection *pxLink;
            pxLink = Asura_AI_Navigation_System::GetWaypointLink(pxTestPoint->Data().m_usWPID, pxTestPoint->Next()->Data().m_usWPID);
            if (!IsValidLinkToTraverse(pxLink)) {

                return false;
            }
        }
        pxTestPoint = pxTestPoint->Next();
    }

    return true;
}






// match: 0x01812120
// Axon_LinkTraverser_GS2::Axon_LinkTraverser_GS2
Axon_LinkTraverser_GS2::Axon_LinkTraverser_GS2()
    : PARENT(2u), m_pxStartGS2Node(NULL)
{
}
// match: 0x01812240
bool Axon_LinkTraverser_GS2::ShouldStart()
{
    if (Axon_LinkTraverser::ShouldStart()) {

        return true;
    } else { } // RULE-EXCEPTION: R17, the original's empty else (no line entry at L380..381); without it match.exe --diff gives CRC, $LN base +1

    GetMovement().GetCurrentPathPoint();







    const Asura_ListElt<Asura_Navigation::PathPoint> *pxFollowPoint = NULL;
    UpdateFollowPoint(&pxFollowPoint);
    return TestFollowPointForGS2(pxFollowPoint);
}
// match: 0x01812320
void Axon_LinkTraverser_GS2::Start()
{
    Axon_LinkTraverser::Start();


    ASURA_ASSERT(m_pxStartGS2Node, "Start() - We do not have a start GS2 Node. We should not have got this far.");
    if (m_pxStartGS2Node != NULL) {

        UseGS2Node(m_pxStartGS2Node);
    }
}
// match: 0x018123F0
void Axon_LinkTraverser_GS2::Stop()
{
    Axon_Behaviour_GS2Actor *pxGS2Behaviour;
    pxGS2Behaviour = static_cast<Axon_Behaviour_GS2Actor *>(Axon_Behaviour::GetChildWithType(&GetMovement(), AXON_BEHAVIOUR_TYPE_GS2_ACTOR, false));
    if (pxGS2Behaviour != NULL) {

        GetMovement().DestroyChildWithType(AXON_BEHAVIOUR_TYPE_GS2_ACTOR, true, false);
    }
}
// match: 0x01812480
void Axon_LinkTraverser_GS2::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour_GS2Actor *pxGS2Behaviour;
    pxGS2Behaviour = static_cast<Axon_Behaviour_GS2Actor *>(Axon_Behaviour::GetChildWithType(&GetMovement(), AXON_BEHAVIOUR_TYPE_GS2_ACTOR, false));
    if (pxGS2Behaviour == NULL) {

        SetFinished(true);
        GetMovement().IncrementCurrentPathPoint();

        return;
    }
    SetFinished(pxGS2Behaviour->IsFinished());
    SetInError(pxGS2Behaviour->IsInError());
    if (IsFinished()) {

        GetMovement().IncrementCurrentPathPoint();
    }

}
// match: 0x01812570
void Axon_LinkTraverser_GS2::UseGS2Node(const Asura_ServerNode_GS2Node *pxStartGS2Node)
{
    Axon_Behaviour_GS2Actor *pxGS2Behaviour;
    pxGS2Behaviour = static_cast<Axon_Behaviour_GS2Actor *>(Axon_Behaviour::GetChildWithType(&GetMovement(), AXON_BEHAVIOUR_TYPE_GS2_ACTOR, false));
    if (pxGS2Behaviour == NULL) {

        pxGS2Behaviour = static_cast<Axon_Behaviour_GS2Actor *>(GetMovement().CreateChildWithType(AXON_BEHAVIOUR_TYPE_GS2_ACTOR, NULL, true));
        if (pxGS2Behaviour != NULL) {

            Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_GS2_USE_NODE, sizeof(Axon_Msg_GS2_Use_Node), 0, NULL);
            if (pxMessage != NULL) {

                Axon_Msg_GS2_Use_Node *pxData = static_cast<Axon_Msg_GS2_Use_Node *>(pxMessage->GetData());
                pxData->Initialise(NULL);
                pxData->SetNodeGuid(pxStartGS2Node->GetGuid());
                pxData->SetTeleportToNode(false);
                pxData->SetMustCreateNewGS2Behaviour(false);
                pxGS2Behaviour->DoHandleMessage(pxMessage);
                Asura_Network::DestroyMessage(pxMessage);
            }
        }
    }
}
// match: 0x018126E0
// Axon_LinkTraverser_GS2::GetGS2NodeFromWaypointID
Asura_ServerNode_GS2Node *Axon_LinkTraverser_GS2::GetGS2NodeFromWaypointID(unsigned short usWaypointID)
{
    int iNumGuids = 0;
    const unsigned int *puGuids = NULL;
    if (Asura_AI_Navigation_System::GetGS2WaypointData().GetGS2NodeGuidsFromWPIndex(usWaypointID, puGuids, iNumGuids)) {

        Asura_ServerNode_GS2Node *pxStartGS2Node = NULL;

        for (int i = 0; i < iNumGuids; ++i) {

            pxStartGS2Node = Asura_ServerNode_GS2Node::FindEntity(puGuids[i]);

            if (pxStartGS2Node != NULL) {

                return pxStartGS2Node;
            }

        }
    }
    return NULL;
}

// match: 0x01812830
void Axon_LinkTraverser_GS2::RenderDebugInfo(Asura_Vector_2 &xTextPos) const
{
    Axon_LinkTraverser::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, 0xFFFFFFFF, 2u, "GS2 Link Traverser");
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}












// match: 0x018128E0
bool Axon_LinkTraverser_GS2::IsValidPathPointToTraverse(const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPoint)
{
    if (pxPathPoint != NULL) {

        const Asura_Navigation::PathPoint &xPP = pxPathPoint->Data();
        if (!(xPP.m_ucFlags & Asura_Navigation::PathPoint::WAYPOINT_POINT)) return false;
        Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(xPP.m_usWPID);
        if (pxWaypoint != NULL && (pxWaypoint->GetFlags() & 0x20) != 0) return true;

    }
    return false;
}
// match: 0x01812990
bool Axon_LinkTraverser_GS2::IsValidLinkToTraverse(const Asura_AI_NavConnection *pxLink)
{
    if (pxLink != NULL) {

        return (pxLink->GetFlags() & 8) != 0;
    }

    return false;
}
// match: 0x01812A00
void Axon_LinkTraverser_GS2::UpdateFollowPoint(const Asura_ListElt<Asura_Navigation::PathPoint> **ppxFollowPoint)
{
    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);
    bool bAtDestination;
    bAtDestination = false;
    const Asura_ListElt<Asura_Navigation::PathPoint> *pxCurrentPP = GetMovement().GetCurrentPathPoint();
    Asura_Vector_3 xTmpFollowPoint;





    Asura_Navigation::GetNearestPositionOnPath(pxCurrentPP, xOwnerPosition, 0.0f, xTmpFollowPoint, bAtDestination, ppxFollowPoint);
}
// match: 0x01812B70
bool Axon_LinkTraverser_GS2::TestFollowPointForGS2(const Asura_ListElt<Asura_Navigation::PathPoint> *pxFollowPoint)
{
    const Asura_ListElt<Asura_Navigation::PathPoint> *pxTmpPoint = GetMovement().GetCurrentPathPoint();
    while (pxTmpPoint != NULL) {

        if (IsValidPathPointToTraverse(pxTmpPoint)) {

            if (pxTmpPoint->Next()) {

                if (IsValidLinkToTraverse(Asura_AI_Navigation_System::GetWaypointLink(pxTmpPoint->Data().m_usWPID, pxTmpPoint->Next()->Data().m_usWPID))) {

                    Asura_ServerNode_GS2Node *pxStartGS2Node = GetGS2NodeFromWaypointID(pxTmpPoint->Data().m_usWPID);
                    if (pxStartGS2Node != NULL) {

                        m_pxStartGS2Node = pxStartGS2Node;
                        return true;
                    }
                }
            }
        }

        if (pxTmpPoint == pxFollowPoint) {

            break;
        }

        pxTmpPoint = pxTmpPoint->Next();
    }

    return false;
}
