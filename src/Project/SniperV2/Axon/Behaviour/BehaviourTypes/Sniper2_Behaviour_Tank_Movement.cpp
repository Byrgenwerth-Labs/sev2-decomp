#include "Behaviour/BehaviourTypes/Sniper2_Behaviour_Tank_Movement.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/Locations/OrientedNode/GamesceneNode/Asura_ServerNode_GS2Node.h"
#include "Entity/Locations/Spline/GamesceneSpline/Asura_ServerNode_GS2Spline.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ServerVehicle_Tank.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_SetMaxSpeed.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_StopAtNode.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_StopVehicle.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_VehicleForceLinkToTake.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System_Vehicle.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"
// data: 0x01A319BC
float Sniper2_Behaviour_Tank_Movement::s_fLookAheadDistance = 5.0f;
// data: 0x01A319C0
float Sniper2_Behaviour_Tank_Movement::s_fMaxVelocity = 15.0f;
// data: 0x01A319C4
float Sniper2_Behaviour_Tank_Movement::s_fAcceleration = 1.5f;
// data: 0x01A319C8
float Sniper2_Behaviour_Tank_Movement::s_fMaxVelocityForTurn = 8.0f;
// data: 0x01A319CC
float Sniper2_Behaviour_Tank_Movement::s_fMaxAngVelocity = 0.8f;
// data: 0x01A319D0
float Sniper2_Behaviour_Tank_Movement::s_fAngVelocityAcceleration = 0.4f;
// data: 0x01A319D4
static float dbg_fConstant = 30.0f;
// data: 0x01A319D8
static float dbg_fAccelAnglePercentage = 0.3f;
// data: 0x01A319DC
static float dbg_fDeccelAnglePercentage = 0.85f;
// data: 0x01A319E0
static const char *s_aszTraversalStateStrings[Sniper2_Behaviour_Tank_Movement::TRAVERSAL_STATE_MAX_STATES] = {
    "TRAVERSAL_STATE_UNSET",
    "TRAVERSAL_STATE_BEGIN",
    "TRAVERSAL_STATE_ON_LINK",
    "TRAVERSAL_STATE_SLOW_DOWN_FOR_DESTINATION",
    "TRAVERSAL_STATE_AT_NODE",
    "TRAVERSAL_STATE_WAITING",
    "TRAVERSAL_STATE_MOVE_TO_DESTINATION",
    "TRAVERSAL_STATE_STOP_TO_SHOOT_THREAT",
    "TRAVERSAL_STATE_TURN_TO_THREAT",
    "TRAVERSAL_STATE_TURN_BACK_TO_ROUTE",
    "TRAVERSAL_STATE_STOP",
    "TRAVERSAL_STATE_AT_END"
};
// data: 0x01A31A10
static const char *s_aszTurningStateStrings[3] = {
    "TURN_MOVEMENT_ACCELERATING",
    "TURN_MOVEMENT_CONSTANT",
    "TURN_MOVEMENT_DECCELERATING"
};
// match: 0x01472C80
Sniper2_Behaviour_Tank_Movement::Sniper2_Behaviour_Tank_Movement(Sniper2_Brain_Vehicle &xBrain)
    : Axon_Behaviour(5u, xBrain)
    , m_pxOurVehicle(static_cast<Sniper2_ServerVehicle_Tank *>(xBrain.GetOwnerVehicle()))
    , m_xBrain(xBrain)
    , m_uCurrentNodeGuid(xBrain.GetVehicleStartGS2Guid())
    , m_eTraversalState(TRAVERSAL_STATE_UNSET)
    , m_uCurrentSplineGuid(999u)
    , m_fCurrentPositionOnSpline(0.0f)
    , m_fDistanceTraveled(0.0f)
    , m_xFollowPoint(Asura_Maths::ZeroVector3)
    , m_fCurrentVelocity(0.0f)
    , m_fDeceleration(0.0f)
    , m_xTurnVectorInterpolator(Asura_Vector_3(0.0f, 0.0f, 1.0f))
    , m_uNextSplineGuid(999u)
    , m_fAngVelocity(s_fMaxAngVelocity)
    , m_xAccelUntilDir(Asura_Maths::ZeroVector3)
    , m_xDeccelFromDir(Asura_Maths::ZeroVector3)
    , m_eTurnMovementState(TURN_MOVEMENT_ACCELERATING)
    , m_xTurnDir(Asura_Maths::ZeroVector3)
    , m_bShouldTurnToThreat(false)
    , m_xTurnDirection(Asura_Maths::ZeroVector3)
    , m_bCloseToDestination(false)
    , m_fMaxVelocity(s_fMaxAngVelocity)
    , m_bThreatIsTurretThreat(false)
    , m_xLastPosition(Asura_Maths::ZeroVector3)
    , m_xSplineEventsUsedList(NULL)
    , m_uStopAtNodeGuid(999u)
    , m_bTurnToFaceMGThreat(true)
    , m_fAcceleration(s_fAcceleration)
    , m_uForcedLinkToTakeGuid(999u)
    , m_bCanStop(true)
    , m_bHasReceivedStopRequest(false)
{
}
// match: 0x01473130
void Sniper2_Behaviour_Tank_Movement::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    ClearUsedSplineEventsList();
    unsigned int uVersion;
    xStream >> uVersion;
    Axon_Behaviour::ReadFromChunkStream(xStream);
    if (uVersion <= CURRENT_TANK_CHUNK_VERSION) {
        xStream >> m_uCurrentNodeGuid;
        unsigned int uTraversalState;
        xStream >> uTraversalState;
        m_eTraversalState = static_cast<TRAVERSAL_STATE>(uTraversalState);
        xStream >> m_uCurrentSplineGuid;
        xStream >> m_fCurrentPositionOnSpline;
        xStream >> m_fDistanceTraveled;
        xStream >> m_xFollowPoint;
        xStream >> m_fCurrentVelocity;
        xStream >> m_fDeceleration;
        xStream >> m_uNextSplineGuid;
        xStream >> m_fAngVelocity;
        xStream >> m_xAccelUntilDir;
        xStream >> m_xDeccelFromDir;
        unsigned int uTurnMovementState;
        xStream >> uTurnMovementState;
        m_eTurnMovementState = static_cast<TURN_MOVEMENT_STATE>(uTurnMovementState);
        xStream >> m_xTurnDir;
        xStream >> m_bShouldTurnToThreat;
        xStream >> m_xTurnDirection;
        xStream >> m_bCloseToDestination;
        xStream >> m_fMaxVelocity;
        xStream >> m_bThreatIsTurretThreat;
        xStream >> m_xLastDirection;
        xStream >> m_uStopAtNodeGuid;
        Asura_Vector_3 xFwd;
        xStream >> xFwd;
        m_xTurnVectorInterpolator.SetTargetValue(xFwd, 0.0f);
        m_xTurnVectorInterpolator.UpdateTimer(Asura_Timers::GetGameTimeSlice());
        unsigned int uNumEntries;
        xStream >> uNumEntries;
        if (uNumEntries > 0u) {
            for (unsigned int u = 0u; u < uNumEntries; ++u) {
                unsigned int uValue;
                xStream >> uValue;
                m_xSplineEventsUsedList.PushBack(uValue);
            }
        }
    }
    if (uVersion <= CURRENT_TANK_CHUNK_VERSION && uVersion > 1u) {
        xStream >> m_fAcceleration;
    }
    if (uVersion <= CURRENT_TANK_CHUNK_VERSION && uVersion > 2u) {
        xStream >> m_uForcedLinkToTakeGuid;
    }
    if (uVersion == CURRENT_TANK_CHUNK_VERSION && uVersion > 3u) {
        xStream >> m_bCanStop;
        xStream >> m_bHasReceivedStopRequest;
    }
    if (uVersion == CURRENT_TANK_CHUNK_VERSION) {
        xStream >> m_xLastPosition;
    }
    m_pxOurVehicle = Sniper2_ServerVehicle_Tank::FindEntity(GetVehicleBrain().GetOwnerGuid());
}



// match: 0x01473680
void Sniper2_Behaviour_Tank_Movement::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_TANK_CHUNK_VERSION;
    Axon_Behaviour::WriteToChunkStream(xStream);
    xStream << m_uCurrentNodeGuid;
    xStream << static_cast<unsigned int>(m_eTraversalState);
    xStream << m_uCurrentSplineGuid;
    xStream << m_fCurrentPositionOnSpline;
    xStream << m_fDistanceTraveled;
    xStream << m_xFollowPoint;
    xStream << m_fCurrentVelocity;
    xStream << m_fDeceleration;
    xStream << m_uNextSplineGuid;
    xStream << m_fAngVelocity;
    xStream << m_xAccelUntilDir;
    xStream << m_xDeccelFromDir;
    xStream << static_cast<unsigned int>(m_eTurnMovementState);
    xStream << m_xTurnDir;
    xStream << m_bShouldTurnToThreat;
    xStream << m_xTurnDirection;
    xStream << m_bCloseToDestination;
    xStream << m_fMaxVelocity;
    xStream << m_bThreatIsTurretThreat;
    xStream << m_xLastDirection;
    xStream << m_uStopAtNodeGuid;
    Asura_Vector_3 xFwd = m_pxOurVehicle->GetOrientation().GetColumn2();
    xStream << xFwd;
    unsigned int uNumEntries = m_xSplineEventsUsedList.GetSize();
    xStream << uNumEntries;
    if (uNumEntries > 0u) {
        for (SplineEventCollection::ConstIterator xListIt = m_xSplineEventsUsedList.BeginIteration(); !xListIt.IsDone(); xListIt.Next()) {
            xStream << xListIt.GetData();
        }
    }
    xStream << m_fAcceleration;
    xStream << m_uForcedLinkToTakeGuid;
    xStream << m_bCanStop;
    xStream << m_bHasReceivedStopRequest;
    xStream << m_xLastPosition;
}













// match: 0x01473A70
bool Sniper2_Behaviour_Tank_Movement::Activate()
{
    bool bOK = Axon_Behaviour::Activate();
    m_pxOurVehicle = static_cast<Sniper2_ServerVehicle_Tank *>(GetVehicleBrain().GetOwnerVehicle());
    if (m_uCurrentNodeGuid != 999u) {
        SwitchToTraversalState(TRAVERSAL_STATE_BEGIN);
    }
    else {





        ASURA_ASSERTF(false, (" Sniper2_Behaviour_Vehicle_Movement::Activate - No Initial Node Set"));
    }
    Asura_Blueprint *pxBlueprint = m_pxOurVehicle->GetBlueprint();
    if (pxBlueprint != NULL) {
        m_fMaxVelocity = pxBlueprint->GetParameterAsFloat(0xF47E3E41, s_fMaxVelocity);
        m_fAcceleration = pxBlueprint->GetParameterAsFloat(0xF0115480, s_fAcceleration);
    }
    m_xLastPosition = m_pxOurVehicle->GetPosition();
    ClearUsedSplineEventsList();
    return bOK;
}







// match: 0x01473C80
void Sniper2_Behaviour_Tank_Movement::Deactivate()
{
    Axon_Behaviour::Deactivate();
}




// match: 0x01473CD0
void Sniper2_Behaviour_Tank_Movement::CheckForSplineEvents()
{
    if (m_uCurrentSplineGuid != 999u) {
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL) {
            if (pxGS2Spline->GetNumSplineEvents() > 0) {
                float fBestDistance = LargeFloat;
                int iBestIndex = -1;
                for (unsigned int u = 0u; u < pxGS2Spline->GetNumSplineEvents(); ++u) {
                    float fCurrSplineEventDistance = pxGS2Spline->GetSplineEventDistance(u);
                    bool bExists = false;
                    for (SplineEventCollection::ConstIterator xListIt(m_xSplineEventsUsedList.BeginIteration()); !xListIt.IsDone(); xListIt.Next()) {
                        if (xListIt.GetData() == u) {
                            bExists = true;
                            break;
                        }
                    }
                    if (!bExists && fCurrSplineEventDistance < fBestDistance) {
                        iBestIndex = u;
                        fBestDistance = fCurrSplineEventDistance;
                    }
                }
                if (iBestIndex != -1) {
                    float fSplineEventDistance = pxGS2Spline->GetSplineEventDistance(iBestIndex);
                    if (m_fDistanceTraveled >= fSplineEventDistance) {
                        pxGS2Spline->SendMessagesForSplineEvent(iBestIndex);
                        m_xSplineEventsUsedList.PushBack(iBestIndex);
                    }
                }
            }
        }
    }
}


















// match: 0x01473F40
void Sniper2_Behaviour_Tank_Movement::ClearUsedSplineEventsList()
{
    m_xSplineEventsUsedList.Clear();
}

// match: 0x01473FA0
void Sniper2_Behaviour_Tank_Movement::PerFrameUpdate(const float fTimeslice)
{
    UpdateThreatStatus();
    CheckForSplineEvents();
    if (m_bCanStop && m_bHasReceivedStopRequest) {
        m_bHasReceivedStopRequest = false;
        SwitchToTraversalState(TRAVERSAL_STATE_STOP);
    }

    switch (m_eTraversalState) {
    case TRAVERSAL_STATE_BEGIN: {
        Asura_ServerNode_GS2Node *pxStartNode = Asura_ServerNode_GS2Node::FindEntity(m_uCurrentNodeGuid);
        if (pxStartNode == NULL) {







            ASURA_ASSERTF(false, "Sniper2_Behaviour_Vehicle_Movement::PerFrameUpdate::TRAVERSAL_STATE_BEGIN Vehicle with guid %d has no start node set", m_pxOurVehicle->GetGuid());
            return;
        }
        Asura_Matrix_3x3 xOri;
        pxStartNode->GetOrientation(xOri);
        m_pxOurVehicle->TeleportTo(pxStartNode->GetPosition(), xOri, true);
        m_xLastPosition = m_pxOurVehicle->GetPosition();
        Asura_Vector_3 xFwd(xOri.e13, xOri.e23, xOri.e33);
        m_xTurnVectorInterpolator.SetTargetValue(xFwd, 0.0f);
        if (!pxStartNode->GetNumberLinks()) {
            SwitchToTraversalState(TRAVERSAL_STATE_AT_END);
        }
        else {
            pxStartNode->SendMessagesForEvent(115);
            SwitchToTraversalState(TRAVERSAL_STATE_ON_LINK);
        }
        pxStartNode->SendMessagesForEvent(11);
        m_pxOurVehicle->SetMovementMode(0u);
        break;
    }
    case TRAVERSAL_STATE_ON_LINK: {
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL) {
            UpdateVelocityDueToAcceleration(fTimeslice);
            UpdateFollowPoint(pxGS2Spline);
            Asura_Vector_3 xVelocity(Asura_Maths::ZeroVector3);
            CalculateVelocityVector(xVelocity);
            GetVehicleBrain().SetVelocity(xVelocity, Axon_Brain::s_xStandardSetParams);
            if (FollowPointHasArrivedAtEndOfSpline(pxGS2Spline)) {
                if (ShouldStopAtNode(pxGS2Spline)) {
                    SwitchToTraversalState(TRAVERSAL_STATE_SLOW_DOWN_FOR_DESTINATION);
                }
                else {
                    SwitchToTraversalState(TRAVERSAL_STATE_MOVE_TO_DESTINATION);
                }
            }
            Asura_Vector_3 xTurnDir = m_xFollowPoint - m_pxOurVehicle->GetPosition();
            xTurnDir.Normalise();
            m_xTurnVectorInterpolator.SetTargetWithAngularVelocity(xTurnDir, s_fMaxAngVelocity);
        }
        m_pxOurVehicle->SetMovementMode(4u);
        break;
    }
    case TRAVERSAL_STATE_MOVE_TO_DESTINATION: {
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL) {
            UpdateVelocityDueToAcceleration(fTimeslice);
            UpdateFollowPoint(pxGS2Spline);
            Asura_Vector_3 xEndPos(Asura_Maths::ZeroVector3);
            float fSplineLength = pxGS2Spline->GetTotalLength();
            pxGS2Spline->GetPositionFromDistance(fSplineLength, xEndPos, NULL);
            Asura_Vector_3 xTurnDir = xEndPos - m_pxOurVehicle->GetPosition();
            xTurnDir.Normalise();
            AdjustVelocityForTurn(fTimeslice);
            Asura_Vector_3 xVelocity = xTurnDir * m_fCurrentVelocity;
            GetVehicleBrain().SetVelocity(xVelocity, Axon_Brain::s_xStandardSetParams);
            m_xTurnVectorInterpolator.SetTargetWithAngularVelocity(xTurnDir, s_fMaxAngVelocity);
            if (m_pxOurVehicle->GetPosition().ApproximatelyEquals(xEndPos, 0.25f)) {
                if (pxGS2Spline->GetTargetGuid() == m_uStopAtNodeGuid || NodeHasNoSpline(pxGS2Spline->GetTargetGuid())) {
                    SwitchToTraversalState(TRAVERSAL_STATE_AT_END);
                }
                else {
                    SwitchToTraversalState(TRAVERSAL_STATE_AT_NODE);
                }
            }
        }
        m_pxOurVehicle->SetMovementMode(4u);
        break;
    }
    case TRAVERSAL_STATE_SLOW_DOWN_FOR_DESTINATION: {
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL) {
            Asura_Vector_3 xEndPos(Asura_Maths::ZeroVector3);
            float fSplineLength = pxGS2Spline->GetTotalLength();
            UpdateFollowPoint(pxGS2Spline);
            pxGS2Spline->GetPositionFromDistance(fSplineLength, xEndPos, NULL);
            Asura_Vector_3 xVelocity;
            if (xEndPos.ApproximatelyEquals(m_pxOurVehicle->GetPosition(), 0.1f)) {
                m_fCurrentVelocity = 0.0f;
            }
            else {
                UpdateVelocityDueToAcceleration(fTimeslice);
            }
            Asura_Vector_3 xTurnDir = xEndPos - m_pxOurVehicle->GetPosition();
            xTurnDir.Normalise();
            float fDot = m_xLastDirection * xTurnDir;
            if (fDot < -0.9f) {
                m_fCurrentVelocity = 0.0f;
            }
            CalculateVelocityVector(xVelocity);
            GetVehicleBrain().SetVelocity(xVelocity, Axon_Brain::s_xStandardSetParams);
            m_xTurnVectorInterpolator.SetTargetWithAngularVelocity(xTurnDir, s_fMaxAngVelocity);
            if (xEndPos.ApproximatelyEquals(m_pxOurVehicle->GetPosition(), 0.1f)) {
                PlayStopAnim();
                if (pxGS2Spline->GetTargetGuid() == m_uStopAtNodeGuid || NodeHasNoSpline(pxGS2Spline->GetTargetGuid())) {
                    SwitchToTraversalState(TRAVERSAL_STATE_AT_END);
                }
                else {
                    SwitchToTraversalState(TRAVERSAL_STATE_AT_NODE);
                }
            }
            m_xLastDirection = xTurnDir;
        }
        m_pxOurVehicle->SetMovementMode(4u);
        break;
    }
    case TRAVERSAL_STATE_AT_END: {
        Asura_ServerNode_GS2Node *pxGS2Node = Asura_ServerNode_GS2Node::FindEntity(m_uCurrentNodeGuid);
        if (pxGS2Node != NULL) {
            Asura_Matrix_3x3 xNodeOri;
            pxGS2Node->GetOrientation(xNodeOri);
            Asura_Vector_3 xTurnDir = xNodeOri.GetColumn2();
            Asura_Vector_3 xTestTurnDir(xTurnDir);
            xTestTurnDir.y = 0.0f;
            xTestTurnDir.Normalise();
            xTurnDir.Normalise();
            Asura_Matrix_3x3 xOri(m_pxOurVehicle->GetOrientation());
            Asura_Vector_3 xFwd = xOri.GetColumn2();
            xFwd.y = 0.0f;
            xFwd.Normalise();
            float fDot = xFwd * xTestTurnDir;
            fDot = Asura_Maths::ClampToRange<float>(fDot, -1.0f, 1.0f);
            Asura_Vector_3 xNewTurnDir;
            if (fDot < -0.95f) {
                Asura_Vector_3 xUp = xOri.GetColumn1();
                Asura_Quat xQuat;
                xQuat.FromMatrix(xOri);
                float fAngle = Asura_Maths::ArcCosine(fDot) * 0.5f;
                xQuat.FromRotation(fAngle, xUp);
                xNewTurnDir = xQuat.RotateVector(xFwd);
            }
            else {
                xNewTurnDir = xTurnDir;
            }
            UpdateAngVelocityForTurn(fTimeslice);
            m_xTurnVectorInterpolator.SetTargetWithAngularVelocity(xNewTurnDir, m_fAngVelocity);
            if (xFwd.ApproximatelyEquals(xNewTurnDir, 0.1f)) {
                m_pxOurVehicle->SetMovementMode(0u);
                GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
            }
            else {
                m_pxOurVehicle->SetMovementMode(1u);
                GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
            }
            if (m_uStopAtNodeGuid == 999u && !NodeHasNoSpline(m_uCurrentNodeGuid)) {
                SwitchToTraversalState(TRAVERSAL_STATE_AT_NODE);
            }
        }
        break;
    }
    case TRAVERSAL_STATE_AT_NODE: {
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL) {
            Asura_Vector_3 xEndPos(Asura_Maths::ZeroVector3);
            pxGS2Spline->GetPositionFromDistance(s_fLookAheadDistance, xEndPos, NULL);
            Asura_Vector_3 xTurnDir = xEndPos - m_pxOurVehicle->GetPosition();
            Asura_Vector_3 xTestTurnDir(xTurnDir);
            xTestTurnDir.y = 0.0f;
            xTestTurnDir.Normalise();
            xTurnDir.Normalise();
            Asura_Matrix_3x3 xOri(m_pxOurVehicle->GetOrientation());
            Asura_Vector_3 xFwd = xOri.GetColumn2();
            xFwd.y = 0.0f;
            xFwd.Normalise();
            float fDot = xFwd * xTestTurnDir;
            fDot = Asura_Maths::ClampToRange<float>(fDot, -1.0f, 1.0f);
            Asura_Vector_3 xNewTurnDir;
            if (fDot < -0.95f) {
                Asura_Vector_3 xUp = xOri.GetColumn1();
                Asura_Quat xQuat;
                xQuat.FromMatrix(xOri);
                float fAngle = Asura_Maths::ArcCosine(fDot) * 0.5f;
                xQuat.FromRotation(fAngle, xUp);
                xNewTurnDir = xQuat.RotateVector(xFwd);
            }
            else {
                xNewTurnDir = xTurnDir;
            }
            UpdateAngVelocityForTurn(fTimeslice);
            m_xTurnVectorInterpolator.SetTargetWithAngularVelocity(xNewTurnDir, m_fAngVelocity);
            Asura_Vector_3 xFwdVec = xOri.GetColumn2();
            if (xFwdVec.ApproximatelyEquals(xNewTurnDir, 0.1f)) {
                SwitchToTraversalState(TRAVERSAL_STATE_ON_LINK);
            }
            m_pxOurVehicle->SetMovementMode(1u);
            GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
        }
        else {
            m_pxOurVehicle->SetMovementMode(0u);
            GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
        }
        break;
    }
    case TRAVERSAL_STATE_STOP_TO_SHOOT_THREAT: {
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL) {
            m_fCurrentVelocity -= m_fDeceleration * Asura_Timers::GetGameTimeSlice();
            if (m_fCurrentVelocity < 0.0f) {
                m_fCurrentVelocity = 0.0f;
            }
            UpdateFollowPoint(pxGS2Spline);
            Asura_Vector_3 xVelocity(Asura_Maths::ZeroVector3);
            CalculateVelocityVector(xVelocity);
            GetVehicleBrain().SetVelocity(xVelocity, Axon_Brain::s_xStandardSetParams);
            Asura_Vector_3 xTurnDir = m_xFollowPoint - m_pxOurVehicle->GetPosition();
            xTurnDir.Normalise();
            m_xTurnVectorInterpolator.SetTargetWithAngularVelocity(xTurnDir, s_fMaxAngVelocity);
        }
        else {
            m_fCurrentVelocity -= m_fDeceleration * Asura_Timers::GetGameTimeSlice();
            if (m_fCurrentVelocity < 0.0f) {
                m_fCurrentVelocity = 0.0f;
            }
        }
        if (m_fCurrentVelocity == 0.0f) {
            if (m_bShouldTurnToThreat) {
                if (m_bThreatIsTurretThreat) {
                    SwitchToTraversalState(TRAVERSAL_STATE_TURN_TO_THREAT);
                }
                else {
                    if (GetVehicleBrain().GetKnowledgeSystem()->IsMGThreatInBodyFOV()) {
                        SwitchToTraversalState(TRAVERSAL_STATE_WAITING);
                    }
                    else {
                        SwitchToTraversalState(TRAVERSAL_STATE_TURN_TO_THREAT);
                    }
                }
            }
            else {
                SwitchToTraversalState(TRAVERSAL_STATE_WAITING);
            }
        }
        m_pxOurVehicle->SetMovementMode(0u);
        break;
    }
    case TRAVERSAL_STATE_STOP: {
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL) {
            if (m_fCurrentVelocity > 0.0f) {
                m_fCurrentVelocity -= m_fDeceleration * Asura_Timers::GetGameTimeSlice();
                if (m_fCurrentVelocity < 0.0f) {
                    m_fCurrentVelocity = 0.0f;
                }
                UpdateFollowPoint(pxGS2Spline);
                Asura_Vector_3 xVelocity(Asura_Maths::ZeroVector3);
                CalculateVelocityVector(xVelocity);
                GetVehicleBrain().SetVelocity(xVelocity, Axon_Brain::s_xStandardSetParams);
                Asura_Vector_3 xTurnDir = m_xFollowPoint - m_pxOurVehicle->GetPosition();
                xTurnDir.Normalise();
                m_xTurnVectorInterpolator.SetTargetWithAngularVelocity(xTurnDir, s_fMaxAngVelocity);
            }
            else {
                GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
            }
        }
        m_pxOurVehicle->SetMovementMode(0u);
        break;
    }
    case TRAVERSAL_STATE_TURN_TO_THREAT: {
        Sniper2_Knowledge *pxKnowledge = NULL;
        if (m_bThreatIsTurretThreat) {
            pxKnowledge = GetVehicleBrain().GetKnowledgeSystem()->GetBestTurretKnowledge();
        }
        else {
            pxKnowledge = GetVehicleBrain().GetKnowledgeSystem()->GetBestMGKnowledge();
        }
        if (pxKnowledge == NULL || (pxKnowledge != NULL && pxKnowledge->GetGuid() == 999u)) {
            if (m_uCurrentSplineGuid != 999u) {
                SwitchToTraversalState(TRAVERSAL_STATE_TURN_BACK_TO_ROUTE);
            }
            else {
                SwitchToTraversalState(TRAVERSAL_STATE_WAITING);
            }
        }
        else {
            Asura_Vector_3 xTurnDir = pxKnowledge->m_xPosition - m_pxOurVehicle->GetPosition();
            xTurnDir.y = 0.0f;
            Asura_Vector_3 xTestTurnDir(xTurnDir);
            xTestTurnDir.y = 0.0f;
            xTestTurnDir.Normalise();
            xTurnDir.Normalise();
            Asura_Matrix_3x3 xOri(m_pxOurVehicle->GetOrientation());
            Asura_Vector_3 xFwd = xOri.GetColumn2();
            xFwd.y = 0.0f;
            xFwd.Normalise();
            float fDot = xFwd * xTestTurnDir;
            fDot = Asura_Maths::ClampToRange<float>(fDot, -1.0f, 1.0f);
            Asura_Vector_3 xNewTurnDir;
            if (fDot < -0.95f) {
                Asura_Vector_3 xUp = xOri.GetColumn1();
                Asura_Quat xQuat;
                xQuat.FromMatrix(xOri);
                float fAngle = Asura_Maths::ArcCosine(fDot) * 0.5f;
                xQuat.FromRotation(fAngle, xUp);
                xNewTurnDir = xQuat.RotateVector(xFwd);
            }
            else {
                xNewTurnDir = xTurnDir;
            }
            m_xTurnVectorInterpolator.SetTargetWithAngularVelocity(xNewTurnDir, s_fMaxAngVelocity);
            Asura_Vector_3 xLeft(xOri.e11, xOri.e21, xOri.e31);
            float fTurnDot = xNewTurnDir * xLeft;
            if (fTurnDot > 0.0f) {
                GetVehicleBrain().SetAngVelocity(s_fMaxAngVelocity);
            }
            else {
                GetVehicleBrain().SetAngVelocity(-s_fMaxAngVelocity);
            }
            if (fDot > 0.95f) {
                SwitchToTraversalState(TRAVERSAL_STATE_WAITING);
            }
        }
        m_pxOurVehicle->SetMovementMode(1u);
        GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
        break;
    }
    case TRAVERSAL_STATE_TURN_BACK_TO_ROUTE: {
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL) {
            Asura_Vector_3 xEndPos(Asura_Maths::ZeroVector3);
            Asura_Vector_3 xStartPos(m_pxOurVehicle->GetPosition());
            pxGS2Spline->GetPositionFromDistance(m_fDistanceTraveled + 0.3f, xEndPos, NULL);
            Asura_Vector_3 xTurnDir = xEndPos - xStartPos;
            Asura_Vector_3 xTestTurnDir(xTurnDir);
            xTestTurnDir.y = 0.0f;
            xTestTurnDir.Normalise();
            xTurnDir.Normalise();
            Asura_Matrix_3x3 xOri(m_pxOurVehicle->GetOrientation());
            Asura_Vector_3 xFwd = xOri.GetColumn2();
            xFwd.y = 0.0f;
            xFwd.Normalise();
            float fDot = xFwd * xTestTurnDir;
            fDot = Asura_Maths::ClampToRange<float>(fDot, -1.0f, 1.0f);
            Asura_Vector_3 xNewTurnDir;
            if (fDot < -0.95f) {
                Asura_Vector_3 xUp = xOri.GetColumn1();
                Asura_Quat xQuat;
                xQuat.FromMatrix(xOri);
                float fAngle = Asura_Maths::ArcCosine(fDot) * 0.5f;
                xQuat.FromRotation(fAngle, xUp);
                xNewTurnDir = xQuat.RotateVector(xFwd);
            }
            else {
                xNewTurnDir = xTurnDir;
            }
            Asura_Vector_3 xLeft(xOri.e11, xOri.e21, xOri.e31);
            float fTurnDot = xNewTurnDir * xLeft;
            if (fTurnDot > 0.0f) {
                GetVehicleBrain().SetAngVelocity(s_fMaxAngVelocity);
            }
            else {
                GetVehicleBrain().SetAngVelocity(-s_fMaxAngVelocity);
            }
            m_xTurnVectorInterpolator.SetTargetWithAngularVelocity(xNewTurnDir, s_fMaxAngVelocity);
            Asura_Vector_3 xFwdVec = xOri.GetColumn2();
            if (xFwdVec.ApproximatelyEquals(xTestTurnDir, 0.1f)) {
                SwitchToTraversalState(TRAVERSAL_STATE_ON_LINK);
            }
            m_pxOurVehicle->SetMovementMode(1u);
            GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
        }
        break;
    }
    case TRAVERSAL_STATE_WAITING: {
        Sniper2_Knowledge *pxKnowledge = NULL;
        if (m_bThreatIsTurretThreat) {
            pxKnowledge = GetVehicleBrain().GetKnowledgeSystem()->GetBestTurretKnowledge();
        }
        else {
            pxKnowledge = GetVehicleBrain().GetKnowledgeSystem()->GetBestMGKnowledge();
        }
        if (pxKnowledge == NULL || (pxKnowledge != NULL && pxKnowledge->GetGuid() == 999u)) {
            if (m_uCurrentSplineGuid != 999u) {
                SwitchToTraversalState(TRAVERSAL_STATE_TURN_BACK_TO_ROUTE);
            }
        }
        m_pxOurVehicle->SetMovementMode(0u);
        GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
        break;
    }
    default:
        break;
    }

    if (Asura_Timers::GetGameTimeScale() > 0.0f) {
        m_xLastPosition = m_pxOurVehicle->GetPosition();
    }
    if (m_eTraversalState != TRAVERSAL_STATE_UNSET) {
        m_xTurnVectorInterpolator.UpdateTimer(Asura_Timers::GetGameTimeSlice());
        GetVehicleBrain().SetOrientation(m_xTurnVectorInterpolator.GetCurrentValue(), Axon_Brain::s_xStandardSetParams);
    }
    m_pxOurVehicle->SetBehaviourVelocity(m_fCurrentVelocity);
}



















































































































































































































































































































// match: 0x01476DA0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Behaviour_Tank_Movement::SwitchToTraversalState(Sniper2_Behaviour_Tank_Movement::TRAVERSAL_STATE eState)
{
    switch (m_eTraversalState) {
    case TRAVERSAL_STATE_UNSET:
        break;
    case TRAVERSAL_STATE_AT_NODE: {
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL) {
            Asura_ServerNode_GS2Node *pxGS2Node = Asura_ServerNode_GS2Node::FindEntity(pxGS2Spline->GetSourceGuid());
            if (pxGS2Node != NULL) {
                pxGS2Node->SendMessagesForEvent(115);
            }
        }
        else {
            Asura_ServerNode_GS2Node *pxGS2Node = Asura_ServerNode_GS2Node::FindEntity(m_uCurrentNodeGuid);
            if (pxGS2Node != NULL) {
                pxGS2Node->SendMessagesForEvent(115);
            }
        }
        break;
    }
    case TRAVERSAL_STATE_SLOW_DOWN_FOR_DESTINATION:
    case TRAVERSAL_STATE_MOVE_TO_DESTINATION: {
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL) {
            m_uCurrentNodeGuid = pxGS2Spline->GetTargetGuid();
            GetVehicleBrain().SetVehicleStartGS2Guid(m_uCurrentNodeGuid);
            pxGS2Spline->SendMessagesForEvent(115);
        }
        m_uCurrentSplineGuid = m_uNextSplineGuid;
        break;
    }
    default:
        break;
    }

    m_eTraversalState = eState;

    switch (m_eTraversalState) {
    case TRAVERSAL_STATE_UNSET:
    case TRAVERSAL_STATE_BEGIN: {
        ChooseLinkToTake(m_uCurrentNodeGuid, m_uCurrentSplineGuid);
        break;
    }
    case TRAVERSAL_STATE_ON_LINK: {
        if (m_uCurrentSplineGuid != 999u) {
            PlayStartAnim();
            Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
            if (pxGS2Spline != NULL) {
                pxGS2Spline->SendMessagesForEvent(11);
                float fLength = pxGS2Spline->GetTotalLength();
                Asura_Vector_3 xStart(Asura_Maths::ZeroVector3);
                Asura_Vector_3 xEnd(Asura_Maths::ZeroVector3);
                pxGS2Spline->GetPositionFromDistance(0.0f, xStart, NULL);
                pxGS2Spline->GetPositionFromDistance(fLength, xEnd, NULL);
                Asura_Vector_3 xNearestPoint(Asura_Maths::ZeroVector3);
                Asura_Maths::GetNearestPointOnLineSegment(xStart, xEnd, m_pxOurVehicle->GetPosition(), xNearestPoint);
                float fDistance = (xStart - xNearestPoint).Magnitude();
                m_fDistanceTraveled = fDistance;
            }
        }
        break;
    }
    case TRAVERSAL_STATE_SLOW_DOWN_FOR_DESTINATION: {
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL) {
            UpdateFollowPoint(pxGS2Spline);
            float fDistanceRemaining = pxGS2Spline->GetTotalLength() - m_fDistanceTraveled;
            m_fDeceleration = (m_fCurrentVelocity * m_fCurrentVelocity) / dbg_fConstant * fDistanceRemaining;
            float fSplineLength = pxGS2Spline->GetTotalLength();
            Asura_Vector_3 xEndPos;
            pxGS2Spline->GetPositionFromDistance(fSplineLength, xEndPos, NULL);
            Asura_Vector_3 xTurnDir = xEndPos - m_pxOurVehicle->GetPosition();
            xTurnDir.Normalise();
            m_xLastDirection = xTurnDir;
        }
        m_bCloseToDestination = false;
        break;
    }
    case TRAVERSAL_STATE_AT_END: {
        m_fDistanceTraveled = 0.0f;
        ClearUsedSplineEventsList();
        Asura_ServerNode_GS2Node *pxGS2Node = Asura_ServerNode_GS2Node::FindEntity(m_uCurrentNodeGuid);
        if (pxGS2Node != NULL) {
            Asura_Vector_3 xEndPos(Asura_Maths::ZeroVector3);
            Asura_Matrix_3x3 xNodeOri;
            pxGS2Node->GetOrientation(xNodeOri);
            m_xTurnDir = xNodeOri.GetColumn2();
            m_xTurnDir.Normalise();
            Asura_Matrix_3x3 xOri(m_pxOurVehicle->GetOrientation());
            Asura_Vector_3 xFwdVec(xOri.e13, xOri.e23, xOri.e33);
            xFwdVec.Normalise();
            float fCosOfTurnAngle = xFwdVec * m_xTurnDir;
            fCosOfTurnAngle = Asura_Maths::ClampToRange<float>(fCosOfTurnAngle, -1.0f, 1.0f);
            float fTurnAngle = Asura_Maths::ArcCosine(fCosOfTurnAngle);
            Asura_Vector_3 xUpVec(xOri.e12, xOri.e22, xOri.e32);
            Asura_Quat xRot;
            float fAccelerationAngle = fTurnAngle * dbg_fAccelAnglePercentage;
            float fDeccelerationAngle = fTurnAngle * dbg_fDeccelAnglePercentage;
            xRot.FromMatrix(xOri);
            xRot.FromRotation(fAccelerationAngle, xUpVec);
            m_xAccelUntilDir = xRot.RotateVector(xFwdVec);
            xRot.FromMatrix(xOri);
            xRot.FromRotation(fDeccelerationAngle, xUpVec);
            m_xDeccelFromDir = xRot.RotateVector(xFwdVec);
            m_eTurnMovementState = TURN_MOVEMENT_ACCELERATING;
            m_fAngVelocity = 0.25f;
            GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
            pxGS2Node->SendMessagesForEvent(11);
        }
        break;
    }
    case TRAVERSAL_STATE_AT_NODE: {
        m_fDistanceTraveled = 0.0f;
        ClearUsedSplineEventsList();
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL) {
            Asura_ServerNode_GS2Node *pxGS2Node = Asura_ServerNode_GS2Node::FindEntity(pxGS2Spline->GetSourceGuid());
            if (pxGS2Node != NULL) {
                pxGS2Node->SendMessagesForEvent(11);
            }
            Asura_Vector_3 xEndPos(Asura_Maths::ZeroVector3);
            pxGS2Spline->GetPositionFromDistance(s_fLookAheadDistance, xEndPos, NULL);
            m_xTurnDir = xEndPos - m_pxOurVehicle->GetPosition();
            m_xTurnDir.Normalise();
            Asura_Matrix_3x3 xOri(m_pxOurVehicle->GetOrientation());
            Asura_Vector_3 xFwdVec(xOri.e13, xOri.e23, xOri.e33);
            xFwdVec.Normalise();
            float fCosOfTurnAngle = xFwdVec * m_xTurnDir;
            fCosOfTurnAngle = Asura_Maths::ClampToRange<float>(fCosOfTurnAngle, -1.0f, 1.0f);
            float fTurnAngle = Asura_Maths::ArcCosine(fCosOfTurnAngle);
            Asura_Vector_3 xUpVec(xOri.e12, xOri.e22, xOri.e32);
            Asura_Quat xRot;
            float fAccelerationAngle = fTurnAngle * dbg_fAccelAnglePercentage;
            float fDeccelerationAngle = fTurnAngle * dbg_fDeccelAnglePercentage;
            xRot.FromMatrix(xOri);
            xRot.FromRotation(fAccelerationAngle, xUpVec);
            m_xAccelUntilDir = xRot.RotateVector(xFwdVec);
            xRot.FromMatrix(xOri);
            xRot.FromRotation(fDeccelerationAngle, xUpVec);
            m_xDeccelFromDir = xRot.RotateVector(xFwdVec);
            m_eTurnMovementState = TURN_MOVEMENT_ACCELERATING;
            m_fAngVelocity = 0.25f;
            GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
        }
        break;
    }
    case TRAVERSAL_STATE_STOP_TO_SHOOT_THREAT:
    case TRAVERSAL_STATE_STOP: {
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL) {
            UpdateFollowPoint(pxGS2Spline);
            m_fDeceleration = 10.0f;
        }
        break;
    }
    case TRAVERSAL_STATE_TURN_TO_THREAT: {
        GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
        break;
    }
    case TRAVERSAL_STATE_TURN_BACK_TO_ROUTE: {
        if (m_uCurrentSplineGuid != 999u) {
            Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
            if (pxGS2Spline != NULL) {
                float fLength = pxGS2Spline->GetTotalLength();
                Asura_Vector_3 xStart(Asura_Maths::ZeroVector3);
                Asura_Vector_3 xEnd(Asura_Maths::ZeroVector3);
                pxGS2Spline->GetPositionFromDistance(0.0f, xStart, NULL);
                pxGS2Spline->GetPositionFromDistance(fLength, xEnd, NULL);
                Asura_Vector_3 xNearestPoint(Asura_Maths::ZeroVector3);
                Asura_Maths::GetNearestPointOnLineSegment(xStart, xEnd, m_pxOurVehicle->GetPosition(), xNearestPoint);
                float fDistance = (xStart - xNearestPoint).Magnitude();
                m_fDistanceTraveled = fDistance;
            }
        }
        GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
        break;
    }
    default:
        break;
    }
}








































































































// match: 0x01477FF0
bool Sniper2_Behaviour_Tank_Movement::NodeHasNoSpline(unsigned int uNodeGuid) const
{
    Asura_ServerNode_GS2Node *pxNode = Asura_ServerNode_GS2Node::FindEntity(uNodeGuid);
    if (pxNode != NULL) {
        if (!pxNode->GetNumberLinks()) {
            return true;
        }
        else {
            return false;
        }
    }
    return true;
}






// match: 0x01478070
void Sniper2_Behaviour_Tank_Movement::ChooseLinkToTake(const unsigned int uSourceNodeGuid, unsigned int &uLinkGuid)
{
    uLinkGuid = 999u;
    Asura_ServerNode_GS2Node *pxSourceNode = Asura_ServerNode_GS2Node::FindEntity(uSourceNodeGuid);
    if (pxSourceNode == NULL) {
        return;
    }
    if (!pxSourceNode->GetNumberLinks()) {
        return;
    }
    unsigned int uNumActiveLinks = 0u;
    for (unsigned int u = 0u; u < pxSourceNode->GetNumberLinks(); ++u) {
        const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
        if (pxLink != NULL) {
            if (pxLink->IsEntityActive()) {
                ++uNumActiveLinks;
            }
        }
    }
    if (uNumActiveLinks == 0u) {
        return;
    }
    if (m_uForcedLinkToTakeGuid != 999u) {
        for (unsigned int u = 0u; u < pxSourceNode->GetNumberLinks(); ++u) {
            const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
            if (pxLink != NULL) {
                if (pxLink->IsEntityActive()) {
                    if (pxLink->GetGuid() == m_uForcedLinkToTakeGuid) {
                        uLinkGuid = m_uForcedLinkToTakeGuid;
                        m_uForcedLinkToTakeGuid = 999u;
                        return;
                    }
                }
            }
        }
    }
    if (pxSourceNode->ShouldUseLinkWeights()) {
        float fTotalWeighting = 0.0f;
        for (unsigned int u = 0u; u < pxSourceNode->GetNumberLinks(); ++u) {
            const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
            if (pxLink != NULL) {
                if (pxLink->IsEntityActive()) {
                    fTotalWeighting += pxSourceNode->GetLinkWeight(u);
                }
            }
        }
        if (fTotalWeighting > 0.0f) {
            const float fRandomWeight = Asura_Random::GetFloat(0.0f, fTotalWeighting);
            float fCumulativeWeighting = 0.0f;
            for (unsigned int u = 0u; u < pxSourceNode->GetNumberLinks(); ++u) {
                const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
                if (pxLink != NULL) {
                    if (pxLink->IsEntityActive()) {
                        fCumulativeWeighting += pxSourceNode->GetLinkWeight(u);
                        if (fCumulativeWeighting >= fRandomWeight) {
                            uLinkGuid = pxLink->GetGuid();
                            return;
                        }
                    }
                }
            }
        }
    }
    const unsigned int uRandomLink = Asura_Random::GetIntU(0u, uNumActiveLinks - 1);
    uNumActiveLinks = 0u;
    for (unsigned int u = 0u; u < pxSourceNode->GetNumberLinks(); ++u) {
        const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
        if (pxLink != NULL) {
            if (pxLink->IsEntityActive()) {
                if (uNumActiveLinks == uRandomLink) {
                    uLinkGuid = pxLink->GetGuid();
                    return;
                }
                ++uNumActiveLinks;
            }
        }
    }
}































// match: 0x014785E0
void Sniper2_Behaviour_Tank_Movement::UpdateFollowPoint(Asura_ServerNode_GS2Spline *pxGS2Spline)
{
    if (Asura_Timers::GetGameTimeScale() > 0.0f) {
        Asura_Vector_3 xVelocityFromLastFrame = m_xLastPosition - m_pxOurVehicle->GetPosition();
        xVelocityFromLastFrame /= Asura_Timers::GetGameTimeSlice();
        float fVelocity = xVelocityFromLastFrame.Magnitude();
        m_fDistanceTraveled += fVelocity * Asura_Timers::GetGameTimeSlice();
        pxGS2Spline->GetPositionFromDistance(m_fDistanceTraveled + s_fLookAheadDistance, m_xFollowPoint, NULL);
    }
}




// match: 0x01478770
void Sniper2_Behaviour_Tank_Movement::UpdateVelocityDueToAcceleration(const float fTimeslice)
{
    if (m_fCurrentVelocity < m_fMaxVelocity) {
        m_fCurrentVelocity += fTimeslice * m_fAcceleration;
        if (m_fCurrentVelocity > m_fMaxVelocity) {
            m_fCurrentVelocity = m_fMaxVelocity;
        }
    }
    else if (m_fCurrentVelocity > m_fMaxVelocity) {
        m_fCurrentVelocity -= fTimeslice * m_fAcceleration;
        if (m_fCurrentVelocity < 0.0f) {
            m_fCurrentVelocity = 0.0f;
        }
    }
}







// match: 0x01478890
void Sniper2_Behaviour_Tank_Movement::CalculateVelocityVector(Asura_Vector_3 &xVelocity)
{
    xVelocity = m_xFollowPoint - m_pxOurVehicle->GetPosition();
    xVelocity.Normalise();
    xVelocity *= m_fCurrentVelocity;
}


// match: 0x01478980
bool Sniper2_Behaviour_Tank_Movement::FollowPointHasArrivedAtEndOfSpline(Asura_ServerNode_GS2Spline *pxGS2Spline)
{
    Asura_Vector_3 xEndPos(Asura_Maths::ZeroVector3);
    float fSplineLength = pxGS2Spline->GetTotalLength();
    pxGS2Spline->GetPositionFromDistance(fSplineLength, xEndPos, NULL);
    if (m_xFollowPoint.ApproximatelyEquals(xEndPos, 0.5f)) {
        return true;
    }
    return false;
}




// match: 0x01478A70
bool Sniper2_Behaviour_Tank_Movement::ShouldStopAtNode(Asura_ServerNode_GS2Spline *pxGS2Spline)
{
    Asura_ServerNode_GS2Node *pxMidNode = Asura_ServerNode_GS2Node::FindEntity(pxGS2Spline->GetTargetGuid());
    if (pxMidNode == NULL) {
        return true;
    }
    ChooseLinkToTake(pxMidNode->GetGuid(), m_uNextSplineGuid);
    Asura_ServerNode_GS2Spline *pxNewGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uNextSplineGuid);
    if (pxNewGS2Spline == NULL) {
        return true;
    }
    Asura_ServerNode_GS2Node *pxNewEndNode = Asura_ServerNode_GS2Node::FindEntity(pxNewGS2Spline->GetTargetGuid());
    if (pxNewEndNode == NULL) {
        return true;
    }
    Asura_Vector_3 xMidPos(Asura_Maths::ZeroVector3);
    Asura_Vector_3 xStartPos(Asura_Maths::ZeroVector3);
    Asura_Vector_3 xEndPos(Asura_Maths::ZeroVector3);
    float fSpline1Length = pxGS2Spline->GetTotalLength();
    float fSpline2Length = pxNewGS2Spline->GetTotalLength();
    pxGS2Spline->GetPositionFromDistance(fSpline1Length, xMidPos, NULL);
    pxGS2Spline->GetPositionFromDistance(0.0f, xStartPos, NULL);
    pxNewGS2Spline->GetPositionFromDistance(fSpline2Length, xEndPos, NULL);
    Asura_Vector_3 xDir1 = xMidPos - xStartPos;
    Asura_Vector_3 xDir2 = xEndPos - xMidPos;
    xDir1.Normalise();
    xDir2.Normalise();
    float fDot = xDir1 * xDir2;
    if (fDot > 0.95f) {
        return false;
    }
    else {
        return true;
    }
}



















// match: 0x01478D30
void Sniper2_Behaviour_Tank_Movement::AdjustVelocityForTurn(const float /*fTimeslice*/)
{
    if (m_fCurrentVelocity > s_fMaxVelocityForTurn) {
        m_fCurrentVelocity -= s_fAcceleration * Asura_Timers::GetGameTimeSlice();
        if (m_fCurrentVelocity < s_fMaxVelocityForTurn) {
            m_fCurrentVelocity = s_fMaxVelocityForTurn;
        }
    }
    else if (m_fCurrentVelocity < s_fMaxVelocityForTurn) {
        m_fCurrentVelocity += s_fAcceleration * Asura_Timers::GetGameTimeSlice();
        if (m_fCurrentVelocity > s_fMaxVelocityForTurn) {
            m_fCurrentVelocity = s_fMaxVelocityForTurn;
        }
    }
}







// match: 0x01478E30
void Sniper2_Behaviour_Tank_Movement::UpdateAngVelocityForTurn(const float /*fTimeslice*/)
{
    Asura_Matrix_3x3 xOri(m_pxOurVehicle->GetOrientation());
    Asura_Vector_3 xFwdVec(xOri.e13, xOri.e23, xOri.e33);
    switch (m_eTurnMovementState) {
    case TURN_MOVEMENT_ACCELERATING: {
        m_fAngVelocity += s_fAngVelocityAcceleration * Asura_Timers::GetGameTimeSlice();
        if (m_fAngVelocity > s_fMaxAngVelocity) {
            m_fAngVelocity = s_fMaxAngVelocity;
        }
        float fDot = xFwdVec * m_xAccelUntilDir;
        if (fDot > 0.95f) {
            m_eTurnMovementState = TURN_MOVEMENT_CONSTANT;
        }
        break;
    }
    case TURN_MOVEMENT_CONSTANT: {
        float fDot = xFwdVec * m_xDeccelFromDir;
        if (fDot > 0.95f) {
            m_eTurnMovementState = TURN_MOVEMENT_DECCELERATING;
        }
        break;
    }
    case TURN_MOVEMENT_DECCELERATING: {
        m_fAngVelocity -= s_fAngVelocityAcceleration * Asura_Timers::GetGameTimeSlice();
        if (m_fAngVelocity < 0.25f) {
            m_fAngVelocity = 0.25f;
        }
        break;
    }
    }
    Asura_Vector_3 xLeft(xOri.e11, xOri.e21, xOri.e31);
    float fDot = m_xTurnDir * xLeft;
    if (fDot > 0.0f) {
        GetVehicleBrain().SetAngVelocity(m_fAngVelocity);
    }
    else {
        GetVehicleBrain().SetAngVelocity(-m_fAngVelocity);
    }
}






















// match: 0x01479180
void Sniper2_Behaviour_Tank_Movement::UpdateThreatStatus()
{
    if (m_pxOurVehicle != NULL) {
        if (!m_pxOurVehicle->GetStopForThreat()) {
            return;
        }
    }
    Sniper2_Knowledge *pxThreatMGKnowledge = GetVehicleBrain().GetKnowledgeSystem()->GetBestMGKnowledge();
    Sniper2_Knowledge *pxThreatTurretKnowledge = GetVehicleBrain().GetKnowledgeSystem()->GetBestTurretKnowledge();
    if (pxThreatTurretKnowledge != NULL) {
        if (pxThreatTurretKnowledge->GetGuid() != 999u) {
            switch (pxThreatTurretKnowledge->m_uSourceClassification) {
            case SNIPER2_ENTITYCLASS_TANK:
                m_bShouldTurnToThreat = true;
                m_bThreatIsTurretThreat = true;
                break;
            default:
                m_bShouldTurnToThreat = false;
                m_bThreatIsTurretThreat = true;
                break;
            }
            if (m_eTraversalState != TRAVERSAL_STATE_STOP_TO_SHOOT_THREAT && m_eTraversalState != TRAVERSAL_STATE_TURN_TO_THREAT && m_eTraversalState != TRAVERSAL_STATE_WAITING) {
                SwitchToTraversalState(TRAVERSAL_STATE_STOP_TO_SHOOT_THREAT);
                if (m_bThreatIsTurretThreat) {
                    return;
                }
            }
        }
    }
    if (pxThreatMGKnowledge != NULL) {
        if (pxThreatMGKnowledge->GetGuid() != 999u) {
            m_bShouldTurnToThreat = m_bTurnToFaceMGThreat;
            if (m_eTraversalState != TRAVERSAL_STATE_STOP_TO_SHOOT_THREAT && m_eTraversalState != TRAVERSAL_STATE_TURN_TO_THREAT && m_eTraversalState != TRAVERSAL_STATE_WAITING) {
                SwitchToTraversalState(TRAVERSAL_STATE_STOP_TO_SHOOT_THREAT);
            }
        }
    }
}


























// match: 0x014793D0
bool Sniper2_Behaviour_Tank_Movement::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case SNIPER2_MSGID_VEHICLE_FORCE_LINK_TO_TAKE: {
        const Sniper2_Message_VehicleForceLinkToTake *pxMsgData = static_cast<const Sniper2_Message_VehicleForceLinkToTake *>(pxMessage->GetData());
        if (pxMsgData != NULL) {
            m_uForcedLinkToTakeGuid = pxMsgData->GetLinkGuid();
        }
        return true;
    }
    case SNIPER2_MSGID_STOP_VEHICLE: {
        const Sniper2_Message_StopVehicle *pxData = static_cast<const Sniper2_Message_StopVehicle *>(pxMessage->GetData());
        if (pxData != NULL) {
            if (!m_bCanStop) {
                m_bHasReceivedStopRequest = true;










                ASURA_ASSERT(pxData->GetWasSentFromCode(), "Sniper2_Behaviour_Truck_Movement::HandleMessage - Receiving a stop Message when we can't stop");
            }
            if (m_bCanStop) {
                if (m_eTraversalState != TRAVERSAL_STATE_STOP) {
                    SwitchToTraversalState(TRAVERSAL_STATE_STOP);
                }
            }
        }
        return true;
    }
    case SNIPER2_MSGID_START_VEHICLE:
        if (!m_pxOurVehicle->GetIsDriverKilled()) {
            SwitchToTraversalState(TRAVERSAL_STATE_ON_LINK);
        }
        return true;
    case SNIPER2_MSGID_SET_VEHICLE_MAX_SPEED: {
        const Sniper2_Message_SetMaxSpeed *pxMsgData = static_cast<const Sniper2_Message_SetMaxSpeed *>(pxMessage->GetData());
        if (pxMsgData != NULL) {
            m_fMaxVelocity = pxMsgData->GetMaxSpeed();
            if (pxMsgData->GetIsInstant()) {
                m_fCurrentVelocity = m_fMaxVelocity;
            }
        }
        return true;
    }
    case SNIPER2_MSGID_STOP_AT_NODE: {
        const Sniper2_Message_StopAtNode *pxMsgData = static_cast<const Sniper2_Message_StopAtNode *>(pxMessage->GetData());
        if (pxMsgData != NULL) {
            m_uStopAtNodeGuid = pxMsgData->GetNodeGuid();
        }
        return true;
    }
    default:
        break;
    }
    return Axon_Behaviour::HandleMessage(pxMessage);
}

























// match: 0x014797F0
void Sniper2_Behaviour_Tank_Movement::PlayStopAnim()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_PLAY_STOP_ANIM, 0u, 0, NULL);
    if (pxMessage != NULL) {
        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(m_pxOurVehicle->GetGuid());
        Asura_Network::Send(pxMessage, true, true);
    }
}



// match: 0x014798C0
void Sniper2_Behaviour_Tank_Movement::PlayStartAnim()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_PLAY_START_ANIM, 0u, 0, NULL);
    if (pxMessage != NULL) {
        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(m_pxOurVehicle->GetGuid());
        Asura_Network::Send(pxMessage, true, true);
    }
}




























// match: 0x01479990
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Behaviour_Tank_Movement::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
    if (pxGS2Spline != NULL) {
        Asura_Vector_3 xEndPos(Asura_Maths::ZeroVector3);
        float fSplineLength = pxGS2Spline->GetTotalLength();
        pxGS2Spline->GetPositionFromDistance(fSplineLength, xEndPos, NULL);
        Asura_Vector_3 xStartPos(Asura_Maths::ZeroVector3);
        pxGS2Spline->GetPositionFromDistance(0.0f, xStartPos, NULL);
        Asura_DebugLineRender::AddSphere(xStartPos, 0.25f, 0xFF0000FF, 4u, 4u);
        Asura_DebugLineRender::AddSphere(xEndPos, 0.25f, 0xFFFF0000, 4u, 4u);
        Asura_DebugLineRender::AddSphere(m_xFollowPoint, 0.25f, 0xFFFFFF00, 4u, 4u);
        Asura_DebugLineRender::AddSphere(m_pxOurVehicle->GetPosition(), 0.25f, 0xFFFFFFFF, 4u, 4u);
        Asura_DebugLineRender::AddLine(xStartPos, xEndPos, 0xFFFFFFFF);
    }
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, 0xFFFFFF00, 4u, s_aszTraversalStateStrings[m_eTraversalState]);
    xTextPos.y += 10.0f;
    Asura_Vector_3 xVelocity;
    m_xBrain.GetVelocity(xVelocity);
    float fVelocity = xVelocity.Magnitude();
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, 0xFFFFFF00, 0x1004u, "Velocity : %0.2f", fVelocity);
    xTextPos.y += 10.0f;
    if (m_eTraversalState == TRAVERSAL_STATE_AT_NODE || m_eTraversalState == TRAVERSAL_STATE_TURN_TO_THREAT || m_eTraversalState == TRAVERSAL_STATE_TURN_BACK_TO_ROUTE) {
        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, 0xFFFFFF00, 0x1004u, "Ang Velocity : %0.2f", m_xBrain.GetAngVelocity());
        xTextPos.y += 10.0f;
        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, 0xFFFFFF00, 4u, s_aszTurningStateStrings[m_eTurnMovementState]);
        xTextPos.y += 10.0f;
    }
    if (pxGS2Spline != NULL) {
        float fSplineLength = pxGS2Spline->GetTotalLength();
        Asura_Vector_3 xStart(Asura_Maths::ZeroVector3);
        Asura_Vector_3 xEnd(Asura_Maths::ZeroVector3);
        pxGS2Spline->GetPositionFromDistance(0.0f, xStart, NULL);
        pxGS2Spline->GetPositionFromDistance(fSplineLength, xEnd, NULL);
        Asura_DebugLineRender::AddSphere(xStart, 0.25f, 0xFF00FF00, 4u, 4u);
        Asura_DebugLineRender::AddSphere(xEnd, 0.25f, 0xFF00FF00, 4u, 4u);
    }
    if (m_uNextSplineGuid != m_uCurrentSplineGuid && m_uNextSplineGuid != 999u) {
        Asura_ServerNode_GS2Spline *pxNextGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uNextSplineGuid);
        if (pxNextGS2Spline != NULL) {
            float fSplineLength = pxNextGS2Spline->GetTotalLength();
            Asura_Vector_3 xEnd(Asura_Maths::ZeroVector3);
            pxGS2Spline->GetPositionFromDistance(fSplineLength, xEnd, NULL);
            Asura_DebugLineRender::AddSphere(xEnd, 0.25f, 0xFF0000FF, 4u, 4u);
        }
    }
    Asura_DebugLineRender::AddSphere(m_xFollowPoint, 0.5f, 0xFFFFFF00, 6u, 4u);
    Asura_Vector_3 xPos(m_pxOurVehicle->GetPosition());
    Asura_DebugLineRender::AddSphere(xPos, 0.5f, 0xFFFFFFFF, 6u, 4u);
    Asura_Vector_3 xCurrent(m_xTurnVectorInterpolator.GetCurrentValue());
    Asura_Vector_3 xTarget(m_xTurnVectorInterpolator.GetTargetValue());
    GetVehicleBrain().GetVelocity(xVelocity);
    xCurrent.Normalise();
    xTarget.Normalise();
    xVelocity.Normalise();
    Asura_DebugLineRender::AddArrow(xPos, xPos + xCurrent * 5.0f, 0xFF00FFFF, 0.125f, 0.0f);
    Asura_DebugLineRender::AddArrow(xPos, xPos + xTarget * 6.0f, 0xFFFF00FF, 0.125f, 0.0f);
    Asura_DebugLineRender::AddArrow(xPos, xPos + xVelocity * 7.0f, 0xFFFFFF00, 0.125f, 0.0f);
}
