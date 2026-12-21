#include "Sniper2_Behaviour_Truck_Movement.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/BrainTypes/Sniper2_Brain_Vehicle.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/Locations/OrientedNode/GamesceneNode/Asura_ServerNode_GS2Node.h"
#include "Entity/Locations/Spline/GamesceneSpline/Asura_ServerNode_GS2Spline.h"
#include "Entity/PhysicalObject/Vehicle/Truck/Sniper2_ServerVehicle_Truck.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_SetMaxSpeed.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_StopAtNode.h"
#include "Entity/StaticMessages/PhysicalObject/Vehicle/Sniper2_Message_StopVehicle.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"
// data: 0x01A31A9C
float Sniper2_Behaviour_Truck_Movement::s_fMaxVelocity = 15.0f;
// data: 0x01A31AA0
float Sniper2_Behaviour_Truck_Movement::s_fAcceleration = 1.5f;
// data: 0x01A31AA4
float Sniper2_Behaviour_Truck_Movement::s_fLookAheadDistance = 5.0f;
// data: 0x01A31AA8
float Sniper2_Behaviour_Truck_Movement::s_fMaxAngVelocity = 1.5f;
// data: 0x01A31AAC
float Sniper2_Behaviour_Truck_Movement::s_fMaxVelocityForTurn = 8.0f;
// data: 0x01A31AB0
float Sniper2_Behaviour_Truck_Movement::s_fMaxVelocityForSharpTurn = 3.0f;
// data: 0x01A31AB4
float Sniper2_Behaviour_Truck_Movement::s_fMaxVelocityForMediumTurn = 5.0f;
// data: 0x01A31AB8
float Sniper2_Behaviour_Truck_Movement::s_fMaxVelocityForShallowTurn = 7.0f;
// data: 0x01A31ABC
static float dbg_fConstant = 20.0f;
// data: 0x01A31AC0
static const char *s_aszTraversalStateStrings[Sniper2_Behaviour_Truck_Movement::TRAVERSAL_STATE_MAX_STATES] = {
    "TRAVERSAL_STATE_UNSET",
    "TRAVERSAL_STATE_BEGIN",
    "TRAVERSAL_STATE_ON_LINK",
    "TRAVERSAL_STATE_AT_NODE",
    "TRAVERSAL_STATE_MOVE_TO_DESTINATION",
    "TRAVERSAL_STATE_WAITING",
    "TRAVERSAL_STATE_SLOW_DOWN_FOR_DESTINATION",
    "TRAVERSAL_STATE_STOP",
};
// match: 0x0147AEC0
Sniper2_Behaviour_Truck_Movement::Sniper2_Behaviour_Truck_Movement(Sniper2_Brain_Vehicle &xBrain)
    : PARENT(5, xBrain)
    , m_pxOurVehicle(xBrain.GetOwnerVehicle())
    , m_xBrain(xBrain)
    , m_eTraversalState(TRAVERSAL_STATE_UNSET)
    , m_uCurrentNodeGuid(xBrain.GetVehicleStartGS2Guid())
    , m_uCurrentSplineGuid(ASURA_GUID_UNREGISTERED)
    , m_fMaxVelocity(0.0f)
    , m_fCurrentVelocity(0.0f)
    , m_fDistanceTraveled(0.0f)
    , m_fDeceleration(0.0f)
    , m_bCloseToDestination(false)
    , m_xTurnVectorInterpolator(Asura_Maths::ZeroVector3)
    , m_xFollowPoint(Asura_Maths::ZeroVector3)
    , m_uNextSplineGuid(ASURA_GUID_UNREGISTERED)
    , m_fMovementAngle(0.0f)
    , m_bFollowPointIsOnNextSpline(false)
    , m_fNextSplineDistanceTravelled(0.0f)
    , m_eLastTraversalState(TRAVERSAL_STATE_UNSET)
    , m_uSplineEventIndex(0)
    , m_bStoppedOnLink(false)
    , m_xLastPosition(Asura_Maths::ZeroVector3)
    , m_bHasRequestedStopAnim(false)
    , m_uStopAtNodeGuid(ASURA_GUID_UNREGISTERED)
    , m_fAcceleration(s_fAcceleration)
    , m_bCanStop(true)
    , m_bHasReceivedStopRequest(false)
    , m_xSplineEventsUsedList(NULL)
{
}
// match: 0x0147B1D0
void Sniper2_Behaviour_Truck_Movement::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    PARENT::ReadFromChunkStream(xStream);

    if (uVersion <= CURRENT_TRUCK_MOVE_CHUNK_VERSION)
    {
        unsigned int uTraversalState;
        xStream >> uTraversalState;
        m_eTraversalState = static_cast<TRAVERSAL_STATE>(uTraversalState);
        xStream >> m_uCurrentNodeGuid;
        xStream >> m_uCurrentSplineGuid;
        xStream >> m_fMaxVelocity;
        xStream >> m_fCurrentVelocity;
        xStream >> m_fDistanceTraveled;
        xStream >> m_fDeceleration;
        xStream >> m_bCloseToDestination;
        xStream >> m_uNextSplineGuid;
        xStream >> m_fMovementAngle;
        xStream >> m_bFollowPointIsOnNextSpline;
        xStream >> m_fNextSplineDistanceTravelled;
        unsigned int uLastTraversalState;
        xStream >> uLastTraversalState;
        m_eLastTraversalState = static_cast<TRAVERSAL_STATE>(uLastTraversalState);
        xStream >> m_uSplineEventIndex;
        xStream >> m_bStoppedOnLink;
        xStream >> m_xLastPosition;
        Asura_Vector_3 xFwd;
        xStream >> xFwd;
        m_xTurnVectorInterpolator.SetTargetValue(xFwd, 0.0f);
        m_xTurnVectorInterpolator.UpdateTimer(Asura_Timers::GetGameTimeSlice());
    }

    if (uVersion <= CURRENT_TRUCK_MOVE_CHUNK_VERSION && uVersion > 1)
    {
        xStream >> m_fAcceleration;
    }

    if (uVersion == CURRENT_TRUCK_MOVE_CHUNK_VERSION)
    {
        xStream >> m_bCanStop;
        xStream >> m_bHasReceivedStopRequest;
        unsigned int uNumEntries;
        xStream >> uNumEntries;
        if (uNumEntries > 0)
        {
            for (unsigned int u = 0; u < uNumEntries; ++u)
            {
                unsigned int uValue;
                xStream >> uValue;
                m_xSplineEventsUsedList.PushBack(uValue);
            }
        }
    }

    m_pxOurVehicle = GetVehicleBrain().GetOwnerVehicle();
}





// match: 0x0147B5F0
void Sniper2_Behaviour_Truck_Movement::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_TRUCK_MOVE_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << static_cast<unsigned int>(m_eTraversalState);
    xStream << m_uCurrentNodeGuid;
    xStream << m_uCurrentSplineGuid;
    xStream << m_fMaxVelocity;
    xStream << m_fCurrentVelocity;
    xStream << m_fDistanceTraveled;
    xStream << m_fDeceleration;
    xStream << m_bCloseToDestination;
    xStream << m_uNextSplineGuid;
    xStream << m_fMovementAngle;
    xStream << m_bFollowPointIsOnNextSpline;
    xStream << m_fNextSplineDistanceTravelled;
    xStream << static_cast<unsigned int>(m_eLastTraversalState);
    xStream << m_uSplineEventIndex;
    xStream << m_bStoppedOnLink;
    xStream << m_xLastPosition;
    Asura_Vector_3 xFwd = m_pxOurVehicle->GetOrientation().GetColumn2();
    xStream << xFwd;
    xStream << m_fAcceleration;
    xStream << m_bCanStop;
    xStream << m_bHasReceivedStopRequest;
    unsigned int uNumEntries = m_xSplineEventsUsedList.GetSize();
    xStream << uNumEntries;
    if (uNumEntries > 0)
    {
        for (SplineEventCollection::ConstIterator xListIt = m_xSplineEventsUsedList.BeginIteration(); !xListIt.IsDone(); xListIt.Next())
        {
            xStream << xListIt.GetData();
        }
    }
}










// match: 0x0147B940
bool Sniper2_Behaviour_Truck_Movement::Activate()
{
    bool bOK = PARENT::Activate();
    if (m_uCurrentNodeGuid != ASURA_GUID_UNREGISTERED)
    {
        SwitchToTraversalState(TRAVERSAL_STATE_BEGIN);
    }
    else
    {


        ASURA_ASSERTF(false, " Sniper2_Behaviour_Vehicle_Movement::Activate - No Initial Node Set");
    }

    Asura_Blueprint *pxBlueprint = m_pxOurVehicle->GetBlueprint();
    if (pxBlueprint != NULL)
    {
        m_fMaxVelocity = pxBlueprint->GetParameterAsFloat(0xF47E3E41, s_fMaxVelocity);
        m_fAcceleration = pxBlueprint->GetParameterAsFloat(0xF0115480, s_fAcceleration);
    }

    m_uSplineEventIndex = 0;
    m_bStoppedOnLink = false;
    m_pxOurVehicle = GetVehicleBrain().GetOwnerVehicle();
    if (m_pxOurVehicle != NULL)
    {
        m_xLastPosition = m_pxOurVehicle->GetPosition();
    }

    if (m_pxOurVehicle->IsDestroyed())
    {
        SetFinished(true);
    }

    return bOK;
}





// match: 0x0147BBB0
void Sniper2_Behaviour_Truck_Movement::Deactivate()
{
    PARENT::Deactivate();
}



// match: 0x0147BC00
void Sniper2_Behaviour_Truck_Movement::CheckForSplineEvents()
{
    if (m_uCurrentSplineGuid != ASURA_GUID_UNREGISTERED)
    {
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL)
        {
            if (pxGS2Spline->GetNumSplineEvents() > 0)
            {
            float fBestDistance = LargeFloat;
            int iBestIndex = -1;
            for (unsigned int u = 0; u < pxGS2Spline->GetNumSplineEvents(); ++u)
            {
                float fCurrSplineEventDistance = pxGS2Spline->GetSplineEventDistance(u);
                bool bExists = false;
                for (SplineEventCollection::ConstIterator xListIt(m_xSplineEventsUsedList.BeginIteration()); !xListIt.IsDone(); xListIt.Next())
                {
                    if (xListIt.GetData() == u)
                    {
                        bExists = true;
                        break;
                    }
                }

                if (!bExists && fCurrSplineEventDistance < fBestDistance)
                {
                    iBestIndex = u;
                    fBestDistance = fCurrSplineEventDistance;
                }
            }

            if (iBestIndex != -1)
            {
                float fSplineEventDistance = pxGS2Spline->GetSplineEventDistance(iBestIndex);
                if (m_fDistanceTraveled >= fSplineEventDistance)
                {
                    pxGS2Spline->SendMessagesForSplineEvent(iBestIndex);
                    m_xSplineEventsUsedList.PushBack(iBestIndex);
                }
            }
            }
        }
    }
}








// match: 0x0147BE10
void Sniper2_Behaviour_Truck_Movement::ClearUsedSplineEventsList()
{
    m_xSplineEventsUsedList.Clear();
}


// match: 0x0147BE70
bool Sniper2_Behaviour_Truck_Movement::UpdateThreatState()
{
    if (m_pxOurVehicle->GetClassification() == SNIPER2_ENTITYCLASS_TRUCK)
    {
        Sniper2_ServerVehicle_Truck *pxTruck = static_cast<Sniper2_ServerVehicle_Truck *>(m_pxOurVehicle);
        if (pxTruck != NULL && pxTruck->GetShouldDismountPassengersOnThreat())
        {
            if (GetVehicleBrain().GetBestTruckKnowledge()->GetGuid() != ASURA_GUID_UNREGISTERED &&
                m_eTraversalState != TRAVERSAL_STATE_STOP &&
                m_eTraversalState != TRAVERSAL_STATE_AT_NODE &&
                m_eTraversalState != TRAVERSAL_STATE_WAITING)
            {
                SwitchToTraversalState(TRAVERSAL_STATE_STOP);
                return true;
            }
        }
    }
    return false;
}








// match: 0x0147BFC0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Behaviour_Truck_Movement::PerFrameUpdate(const float fTimeslice)
{
    m_pxOurVehicle = GetVehicleBrain().GetOwnerVehicle();
    if (m_pxOurVehicle->IsDestroyed())
    {
        SetFinished(true);
    }

    if (UpdateThreatState())
    {
        return;
    }

    CheckForSplineEvents();

    if (m_bCanStop && m_bHasReceivedStopRequest)
    {
        m_bHasReceivedStopRequest = false;
        SwitchToTraversalState(TRAVERSAL_STATE_STOP);
    }

    switch (m_eTraversalState)
    {
    case TRAVERSAL_STATE_BEGIN:
        {
            Asura_ServerNode_GS2Node *pxStartNode = Asura_ServerNode_GS2Node::FindEntity(m_uCurrentNodeGuid);
            if (pxStartNode == NULL)
            {



                ASURA_ASSERTF(false, "Sniper2_Behaviour_Vehicle_Movement::PerFrameUpdate::TRAVERSAL_STATE_BEGIN Vehicle with guid %d has no start node set", m_pxOurVehicle->GetGuid());
                return;
            }

            Asura_Matrix_3x3 xOri;
            pxStartNode->GetOrientation(xOri);
            m_pxOurVehicle->TeleportTo(pxStartNode->GetPosition(), xOri, true);
            m_xLastPosition = m_pxOurVehicle->GetPosition();
            Asura_Vector_3 xFwd(xOri.e13, xOri.e23, xOri.e33);
            m_xTurnVectorInterpolator.SetTargetValue(xFwd, 0.0f);

            if (m_uCurrentSplineGuid != ASURA_GUID_UNREGISTERED)
            {
                pxStartNode->SendMessagesForEvent(115);
                SwitchToTraversalState(TRAVERSAL_STATE_ON_LINK);
            }
            else
            {
                SwitchToTraversalState(TRAVERSAL_STATE_WAITING);
            }

            pxStartNode->SendMessagesForEvent(11);
            m_pxOurVehicle->SetMovementMode(0);
        }
        break;

    case TRAVERSAL_STATE_ON_LINK:
        {
            Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
            if (pxGS2Spline != NULL)
            {
                UpdateVelocity(fTimeslice);
                UpdateFollowPoint(pxGS2Spline);
                Asura_Vector_3 xVelocity(Asura_Maths::ZeroVector3);
                CalculateVelocityVector(xVelocity, m_xFollowPoint);
                GetVehicleBrain().SetVelocity(xVelocity, Axon_Brain::s_xStandardSetParams);
                if (FollowPointHasArrivedAtEndOfSpline(pxGS2Spline))
                {
                    if (ShouldStopAtNode(pxGS2Spline))
                    {
                        SwitchToTraversalState(TRAVERSAL_STATE_SLOW_DOWN_FOR_DESTINATION);
                    }
                    else
                    {
                        SwitchToTraversalState(TRAVERSAL_STATE_MOVE_TO_DESTINATION);
                    }
                }

                Asura_Vector_3 xTurnDir = m_xFollowPoint - m_pxOurVehicle->GetPosition();
                xTurnDir.Normalise();
                float fGameTimeScale = Asura_Timers::GetGameTimeScale();
                if (fGameTimeScale < 0.001f)
                {
                    fGameTimeScale = 0.001f;
                }
                m_xTurnVectorInterpolator.SetTargetWithAngularVelocity(xTurnDir, s_fMaxAngVelocity * fGameTimeScale);
                m_pxOurVehicle->SetMovementMode(4);
            }
            else
            {
                SwitchToTraversalState(TRAVERSAL_STATE_WAITING);
            }
        }
        break;

    case TRAVERSAL_STATE_MOVE_TO_DESTINATION:
        {
            Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
            if (pxGS2Spline != NULL)
            {
                UpdateFollowPoint(pxGS2Spline);
                float fSplineLength = pxGS2Spline->GetTotalLength();
                Asura_Vector_3 xEndPos(Asura_Maths::ZeroVector3);
                pxGS2Spline->GetPositionFromDistance(fSplineLength, xEndPos, NULL);
                Asura_Vector_3 xTurnDir(Asura_Maths::ZeroVector3);
                bool bLookAheadIsBeyondEndOfSpline = false;
                m_bFollowPointIsOnNextSpline = false;
                if (m_fDistanceTraveled + s_fLookAheadDistance < fSplineLength)
                {
                    xTurnDir = m_xFollowPoint - m_pxOurVehicle->GetPosition();
                }
                else
                {
                    Asura_ServerNode_GS2Spline *pxNextGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uNextSplineGuid);
                    if (pxNextGS2Spline != NULL)
                    {
                        float fDistanceLeft = fSplineLength - m_fDistanceTraveled;
                        float fLookAheadForNextSpline = s_fLookAheadDistance - fDistanceLeft;
                        m_fNextSplineDistanceTravelled = fLookAheadForNextSpline;
                        pxNextGS2Spline->GetPositionFromDistance(fLookAheadForNextSpline, m_xFollowPoint, NULL);
                        xTurnDir = m_xFollowPoint - m_pxOurVehicle->GetPosition();
                        m_bFollowPointIsOnNextSpline = true;
                        if (fLookAheadForNextSpline >= s_fLookAheadDistance)
                        {
                            bLookAheadIsBeyondEndOfSpline = true;
                        }
                    }
                    else
                    {





























                        ASURA_ASSERTF(false, "Sniper2_Behaviour_Truck_Movement::PerFrameUpdate - TRAVERSAL_STATE_MOVE_TO_DESTINATION - we should never be here!");
                    }
                }

                xTurnDir.Normalise();
                UpdateVelocity(fTimeslice);
                Asura_Vector_3 xVelocity(Asura_Maths::ZeroVector3);
                CalculateVelocityVector(xVelocity, m_xFollowPoint);
                GetVehicleBrain().SetVelocity(xVelocity, Axon_Brain::s_xStandardSetParams);
                float fGameTimeScale = Asura_Timers::GetGameTimeScale();
                if (fGameTimeScale < 0.001f)
                {
                    fGameTimeScale = 0.001f;
                }
                m_xTurnVectorInterpolator.SetTargetWithAngularVelocity(xTurnDir, s_fMaxAngVelocity * fGameTimeScale);
                if (bLookAheadIsBeyondEndOfSpline)
                {
                    m_bStoppedOnLink = false;
                    SwitchToTraversalState(TRAVERSAL_STATE_ON_LINK);
                }
                m_pxOurVehicle->SetMovementMode(4);
            }
        }
        break;

    case TRAVERSAL_STATE_SLOW_DOWN_FOR_DESTINATION:
        {
            const float fThreshholdMinVelocity = 0.5f;
            Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
            if (pxGS2Spline != NULL)
            {
                UpdateFollowPoint(pxGS2Spline);
                Asura_Vector_3 xEndPos(Asura_Maths::ZeroVector3);
                float fSplineLength = pxGS2Spline->GetTotalLength();
                pxGS2Spline->GetPositionFromDistance(fSplineLength, xEndPos, NULL);
                Asura_Vector_3 xTurnDir = xEndPos - m_pxOurVehicle->GetPosition();
                float fDistanceFromEnd = xTurnDir.Normalise();
                if (!m_bCloseToDestination && fDistanceFromEnd < 3.0f)
                {
                    m_fCurrentVelocity -= fTimeslice * m_fDeceleration;
                    if (m_fCurrentVelocity < fThreshholdMinVelocity)
                    {
                        m_fCurrentVelocity = fThreshholdMinVelocity;
                    }
                }

                if (fDistanceFromEnd < 0.65f)
                {
                    m_bCloseToDestination = true;
                    m_fCurrentVelocity -= fTimeslice * m_fDeceleration;
                    if (m_fCurrentVelocity < 0.0f)
                    {
                        m_fCurrentVelocity = 0.0f;
                    }
                }
                else if (fDistanceFromEnd < 0.85f)
                {
                    m_bCloseToDestination = false;
                    m_fCurrentVelocity = fThreshholdMinVelocity;
                }

                m_fCurrentVelocity = Asura_Timers::GetGameTimeScale() * m_fCurrentVelocity;
                Asura_Vector_3 xVelocity(Asura_Maths::ZeroVector3);
                CalculateVelocityVector(xVelocity, xEndPos);
                GetVehicleBrain().SetVelocity(xVelocity, Axon_Brain::s_xStandardSetParams);
                float fGameTimeScale = Asura_Timers::GetGameTimeScale();
                if (fGameTimeScale < 0.001f)
                {
                    fGameTimeScale = 0.001f;
                }
                m_xTurnVectorInterpolator.SetTargetWithAngularVelocity(xTurnDir, s_fMaxAngVelocity * fGameTimeScale);
                if (m_fCurrentVelocity == 0.0f)
                {
                    PlayStopAnim();
                    m_bStoppedOnLink = false;
                    SwitchToTraversalState(TRAVERSAL_STATE_AT_NODE);
                }
                m_pxOurVehicle->SetMovementMode(4);
            }
        }
        break;

    case TRAVERSAL_STATE_STOP:
        {
            if (m_fCurrentVelocity > 0.0f)
            {
                m_fCurrentVelocity -= fTimeslice * m_fDeceleration;
                if (m_fCurrentVelocity < 0.0f)
                {
                    m_fCurrentVelocity = 0.0f;
                }

                Asura_Matrix_3x3 xOri = m_pxOurVehicle->GetOrientation();
                Asura_Vector_3 xFwd = xOri.GetColumn2();
                xFwd.Normalise();
                m_xFollowPoint = m_pxOurVehicle->GetPosition() + (xFwd * s_fLookAheadDistance);
                Asura_Vector_3 xVelocity(Asura_Maths::ZeroVector3);
                CalculateVelocityVector(xVelocity, m_xFollowPoint);
                GetVehicleBrain().SetVelocity(xVelocity, Axon_Brain::s_xStandardSetParams);
                Asura_Vector_3 xTurnDir = m_xFollowPoint - m_pxOurVehicle->GetPosition();
                xTurnDir.Normalise();
                float fGameTimeScale = Asura_Timers::GetGameTimeScale();
                if (fGameTimeScale < 0.001f)
                {
                    fGameTimeScale = 0.001f;
                }
                m_xTurnVectorInterpolator.SetTargetWithAngularVelocity(xTurnDir, s_fMaxAngVelocity * fGameTimeScale);
                m_pxOurVehicle->SetMovementMode(4);
            }
            else
            {
                if (!m_bHasRequestedStopAnim)
                {
                    PlayStopAnim();
                    m_bHasRequestedStopAnim = true;
                }
                GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
                m_pxOurVehicle->SetMovementMode(0);
            }
        }
        break;

    case TRAVERSAL_STATE_AT_NODE:
    case TRAVERSAL_STATE_WAITING:
        {
            if (m_uStopAtNodeGuid == ASURA_GUID_UNREGISTERED)
            {
                m_uNextSplineGuid = ASURA_GUID_UNREGISTERED;
                ChooseLinkToTake(m_uCurrentNodeGuid, m_uNextSplineGuid);
                if (m_uNextSplineGuid != ASURA_GUID_UNREGISTERED)
                {
                    SwitchToTraversalState(TRAVERSAL_STATE_ON_LINK);
                }
            }
            GetVehicleBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::s_xStandardSetParams);
            m_pxOurVehicle->SetMovementMode(0);
        }
        break;

    default:
        break;
    }

    if (Asura_Timers::GetGameTimeScale() > 0.0f)
    {
        m_xLastPosition = m_pxOurVehicle->GetPosition();
    }

    if (m_eTraversalState != TRAVERSAL_STATE_UNSET)
    {
        m_xTurnVectorInterpolator.UpdateTimer(fTimeslice);
        UpdateMovementAngle();
        GetVehicleBrain().SetOrientation(m_xTurnVectorInterpolator.GetCurrentValue(), Axon_Brain::s_xStandardSetParams);
    }

    m_pxOurVehicle->SetBehaviourVelocity(m_fCurrentVelocity);
}












































// match: 0x0147D550
void Sniper2_Behaviour_Truck_Movement::UpdateMovementAngle()
{
    if (m_uCurrentSplineGuid == ASURA_GUID_UNREGISTERED)
    {
        m_fMovementAngle = 0.0f;
        m_pxOurVehicle->SetMovementAngle(0.0f);
        return;
    }

    Asura_ServerNode_GS2Spline *pxGS2Spline = NULL;
    Asura_Vector_3 xTangent(Asura_Maths::ZeroVector3);
    if (!m_bFollowPointIsOnNextSpline)
    {
        pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        pxGS2Spline->GetTangentFromDistance(m_fDistanceTraveled + s_fLookAheadDistance, xTangent);
    }
    else
    {
        pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uNextSplineGuid);
        pxGS2Spline->GetTangentFromDistance(m_fNextSplineDistanceTravelled, xTangent);
    }

    xTangent.Normalise();
    Asura_Vector_3 xFwd = m_pxOurVehicle->GetOrientation().GetColumn2();
    xFwd.Normalise();
    m_pxOurVehicle->SetTargetTurnDirection(xTangent);
    Asura_Vector_3 xOurPos = m_pxOurVehicle->GetPosition();
    Asura_Vector_3 xLeft = m_pxOurVehicle->GetOrientation().GetColumn0();
    float fDistOrigToPlane = 0.0f;
    float fDistToPlane = 0.0f;
    xLeft.Normalise();
    fDistOrigToPlane = xLeft * xOurPos;
    fDistToPlane = fDistOrigToPlane - (xLeft * (xOurPos + xTangent));
    float fDot = xTangent * xFwd;
    fDot = Asura_Maths::ClampToRange(fDot, -1.0f, 1.0f);
    m_fMovementAngle = Asura_Maths::ArcCosine(fDot);
    if (fDistToPlane <= 0.0f)
    {
        m_pxOurVehicle->SetMovementAngle(m_fMovementAngle);
    }
    else
    {
        m_pxOurVehicle->SetMovementAngle(-m_fMovementAngle);
    }
}















// match: 0x0147DB70
void Sniper2_Behaviour_Truck_Movement::SwitchToTraversalState(Sniper2_Behaviour_Truck_Movement::TRAVERSAL_STATE eState)
{
    switch (m_eTraversalState)
    {
    case TRAVERSAL_STATE_MOVE_TO_DESTINATION:
    case TRAVERSAL_STATE_SLOW_DOWN_FOR_DESTINATION:
        {
            Asura_ServerNode_GS2Spline *pxLastGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxLastGS2Spline != NULL)
        {
            pxLastGS2Spline->SendMessagesForEvent(115);
            if (m_uNextSplineGuid == ASURA_GUID_UNREGISTERED)
            {
                Asura_ServerNode_GS2Node *pxGS2Node = Asura_ServerNode_GS2Node::FindEntity(pxLastGS2Spline->GetTargetGuid());
                if (pxGS2Node != NULL)
                {
                    pxGS2Node->SendMessagesForEvent(11);
                    m_uCurrentNodeGuid = pxLastGS2Spline->GetTargetGuid();
                }
            }
        }

        m_uCurrentSplineGuid = m_uNextSplineGuid;
        m_uNextSplineGuid = ASURA_GUID_UNREGISTERED;
        m_bFollowPointIsOnNextSpline = false;
        Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
        if (pxGS2Spline != NULL)
        {
            m_uCurrentNodeGuid = pxGS2Spline->GetSourceGuid();
            GetVehicleBrain().SetVehicleStartGS2Guid(m_uCurrentNodeGuid);
            Asura_ServerNode_GS2Node *pxGS2Node = Asura_ServerNode_GS2Node::FindEntity(pxGS2Spline->GetSourceGuid());
            if (pxGS2Node != NULL)
            {
                pxGS2Node->SendMessagesForEvent(11);
                if (eState == TRAVERSAL_STATE_ON_LINK)
                {
                    pxGS2Node->SendMessagesForEvent(115);
                }
            }
        }
        }
        break;
    case TRAVERSAL_STATE_UNSET:
    case TRAVERSAL_STATE_BEGIN:
    case TRAVERSAL_STATE_ON_LINK:
    case TRAVERSAL_STATE_AT_NODE:
    case TRAVERSAL_STATE_WAITING:
    case TRAVERSAL_STATE_STOP:
        break;
    default:
        break;
    }

    m_eLastTraversalState = m_eTraversalState;
    m_eTraversalState = eState;

    switch (m_eTraversalState)
    {
    case TRAVERSAL_STATE_UNSET:
    case TRAVERSAL_STATE_BEGIN:
        ChooseLinkToTake(m_uCurrentNodeGuid, m_uCurrentSplineGuid);
        break;

    case TRAVERSAL_STATE_ON_LINK:
        {
            if (!m_bStoppedOnLink)
            {
                m_uSplineEventIndex = 0;
            }

            m_uNextSplineGuid = ASURA_GUID_UNREGISTERED;
            if (m_uCurrentSplineGuid != ASURA_GUID_UNREGISTERED)
            {
                if (m_fCurrentVelocity < 1.0f)
                {
                    PlayStartAnim();
                }

                Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
                if (pxGS2Spline != NULL)
                {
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
        }
        break;

    case TRAVERSAL_STATE_STOP:
        {
            m_bHasRequestedStopAnim = false;
            m_bStoppedOnLink = true;
            float fDistanceRemaining = 5.0f;
            m_fDeceleration = (m_fCurrentVelocity * m_fCurrentVelocity) / (Asura_Timers::GetGameTimeScale() * dbg_fConstant) * fDistanceRemaining;
        }
        break;

    case TRAVERSAL_STATE_SLOW_DOWN_FOR_DESTINATION:
        {
            Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
            if (pxGS2Spline != NULL)
            {
                UpdateFollowPoint(pxGS2Spline);
                float fDistanceRemaining = pxGS2Spline->GetTotalLength() - m_fDistanceTraveled;
                m_fDeceleration = (m_fCurrentVelocity * m_fCurrentVelocity) / (Asura_Timers::GetGameTimeScale() * dbg_fConstant) * fDistanceRemaining;
            }
            m_bCloseToDestination = false;
        }
        break;

    case TRAVERSAL_STATE_AT_NODE:
        {
            Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
            if (pxGS2Spline != NULL)
            {
                Asura_ServerNode_GS2Node *pxGS2Node = Asura_ServerNode_GS2Node::FindEntity(pxGS2Spline->GetTargetGuid());
                if (pxGS2Node != NULL)
                {
                    pxGS2Node->SendMessagesForEvent(11);
                    m_uCurrentNodeGuid = pxGS2Node->GetGuid();
                }
            }
            else
            {
                Asura_ServerNode_GS2Node *pxGS2Node = Asura_ServerNode_GS2Node::FindEntity(m_uCurrentNodeGuid);
                if (pxGS2Node != NULL)
                {
                    pxGS2Node->SendMessagesForEvent(11);
                    m_uCurrentNodeGuid = pxGS2Node->GetGuid();
                }
            }
        }
        break;

    case TRAVERSAL_STATE_MOVE_TO_DESTINATION:
    case TRAVERSAL_STATE_WAITING:
    default:
        break;
    }
}





























// match: 0x0147E1D0
void Sniper2_Behaviour_Truck_Movement::UpdateVelocity(const float fTimeslice)
{
    if (m_fCurrentVelocity < m_fMaxVelocity)
    {
        m_fCurrentVelocity += fTimeslice * m_fAcceleration;
        if (m_fCurrentVelocity > m_fMaxVelocity)
        {
            m_fCurrentVelocity = m_fMaxVelocity;
        }
    }
    else if (m_fCurrentVelocity > m_fMaxVelocity)
    {
        m_fCurrentVelocity -= fTimeslice * m_fAcceleration;
        if (m_fCurrentVelocity < 0.0f)
        {
            m_fCurrentVelocity = 0.0f;
        }
    }
}




// match: 0x0147E2E0
void Sniper2_Behaviour_Truck_Movement::UpdateFollowPoint(Asura_ServerNode_GS2Spline *pxGS2Spline)
{
    if (Asura_Timers::GetGameTimeScale() > 0.0f)
    {
        Asura_Vector_3 xVelocityFromLastFrame = m_xLastPosition - m_pxOurVehicle->GetPosition();
        xVelocityFromLastFrame /= Asura_Timers::GetGameTimeSlice();
        float fVelocity = xVelocityFromLastFrame.Magnitude();
        m_fDistanceTraveled += Asura_Timers::GetGameTimeSlice() * fVelocity;
        pxGS2Spline->GetPositionFromDistance(m_fDistanceTraveled + s_fLookAheadDistance, m_xFollowPoint, NULL);
    }
}




// match: 0x0147E470
void Sniper2_Behaviour_Truck_Movement::CalculateVelocityVector(Asura_Vector_3 &xVelocity, Asura_Vector_3 &xToPosition)
{
    Asura_Vector_3 xPosition = m_pxOurVehicle->GetPosition();
    xVelocity = xToPosition - xPosition;
    Asura_Vector_3 xSurfaceNormal;
    m_pxOurVehicle->GetSurfaceNormalOurPosition(xSurfaceNormal);
    xVelocity += xSurfaceNormal;
    xVelocity.Normalise();
    Asura_Vector_3 xNewVelocity(Asura_Maths::ZeroVector3);
    Asura_Maths::ResolveToPlane(xSurfaceNormal, xVelocity, xNewVelocity);
    xVelocity = xNewVelocity;
    xVelocity *= m_fCurrentVelocity;
}








// match: 0x0147E650
bool Sniper2_Behaviour_Truck_Movement::FollowPointHasArrivedAtEndOfSpline(Asura_ServerNode_GS2Spline *pxGS2Spline)
{
    Asura_Vector_3 xEndPos(Asura_Maths::ZeroVector3);
    float fSplineLength = pxGS2Spline->GetTotalLength();
    pxGS2Spline->GetPositionFromDistance(fSplineLength, xEndPos, NULL);
    if (m_xFollowPoint.ApproximatelyEquals(xEndPos, 0.5f))
    {
        return true;
    }
    return false;
}




// match: 0x0147E750
void Sniper2_Behaviour_Truck_Movement::AdjustVelocityForTurn(const float fTimeslice)
{
    if (m_fCurrentVelocity > s_fMaxVelocityForTurn)
    {
        m_fCurrentVelocity -= fTimeslice * s_fAcceleration;
        if (m_fCurrentVelocity < s_fMaxVelocityForTurn)
        {
            m_fCurrentVelocity = s_fMaxVelocityForTurn;
        }
    }
    else if (m_fCurrentVelocity < s_fMaxVelocityForTurn)
    {
        m_fCurrentVelocity += fTimeslice * s_fAcceleration;
        if (m_fCurrentVelocity > s_fMaxVelocityForTurn)
        {
            m_fCurrentVelocity = s_fMaxVelocityForTurn;
        }
    }
    m_fCurrentVelocity = Asura_Timers::GetGameTimeScale() * m_fCurrentVelocity;
}





// match: 0x0147E880
bool Sniper2_Behaviour_Truck_Movement::ShouldStopAtNode(Asura_ServerNode_GS2Spline *pxGS2Spline)
{
    Asura_ServerNode_GS2Node *pxMidNode = Asura_ServerNode_GS2Node::FindEntity(pxGS2Spline->GetTargetGuid());
    if (pxMidNode == NULL)
    {
        return true;
    }
    ChooseLinkToTake(pxMidNode->GetGuid(), m_uNextSplineGuid);
    Asura_ServerNode_GS2Spline *pxNewGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uNextSplineGuid);
    if (pxNewGS2Spline == NULL)
    {
        return true;
    }
    else if (pxMidNode->GetGuid() == m_uStopAtNodeGuid)
    {
        return true;
    }
    return false;
}








// match: 0x0147E960
void Sniper2_Behaviour_Truck_Movement::ChooseLinkToTake(const unsigned int uSourceNodeGuid, unsigned int &uLinkGuid)
{
    uLinkGuid = ASURA_GUID_UNREGISTERED;
    Asura_ServerNode_GS2Node *pxSourceNode = Asura_ServerNode_GS2Node::FindEntity(uSourceNodeGuid);
    if (pxSourceNode == NULL)
    {
        return;
    }
    if (pxSourceNode->GetNumberLinks() == 0)
    {
        return;
    }

    unsigned int uNumActiveLinks = 0;
    for (unsigned int u = 0; u < pxSourceNode->GetNumberLinks(); ++u)
    {
        const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
        if (pxLink != NULL && pxLink->IsEntityActive())
        {
            ++uNumActiveLinks;
        }
    }

    if (uNumActiveLinks == 0)
    {
        return;
    }

    if (pxSourceNode->ShouldUseLinkWeights())
    {
        float fTotalWeighting = 0.0f;
        for (unsigned int u = 0; u < pxSourceNode->GetNumberLinks(); ++u)
        {
            const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
            if (pxLink != NULL && pxLink->IsEntityActive())
            {
                fTotalWeighting += pxSourceNode->GetLinkWeight(u);
            }
        }

        if (fTotalWeighting > 0.0f)
        {
            const float fRandomWeight = Asura_Random::GetFloat(0.0f, fTotalWeighting);
            float fCumulativeWeighting = 0.0f;
            for (unsigned int u = 0; u < pxSourceNode->GetNumberLinks(); ++u)
            {
                const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
                if (pxLink != NULL && pxLink->IsEntityActive())
                {
                    fCumulativeWeighting += pxSourceNode->GetLinkWeight(u);
                    if (fCumulativeWeighting >= fRandomWeight)
                    {
                        uLinkGuid = pxLink->GetGuid();
                        return;
                    }
                }
            }
        }
    }

    const unsigned int uRandomLink = Asura_Random::GetIntU(0, uNumActiveLinks - 1);
    uNumActiveLinks = 0;
    for (unsigned int u = 0; u < pxSourceNode->GetNumberLinks(); ++u)
    {
        const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(pxSourceNode->GetLink(u));
        if (pxLink != NULL && pxLink->IsEntityActive())
        {
            if (uNumActiveLinks == uRandomLink)
            {
                uLinkGuid = pxLink->GetGuid();
                return;
            }
            ++uNumActiveLinks;
        }
    }
}



















// match: 0x0147ECD0
bool Sniper2_Behaviour_Truck_Movement::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID())
    {
    case SNIPER2_MSGID_VEHICLE_CAN_STOP:
        {
            m_bCanStop = true;
            return true;
        }
        break;

    case SNIPER2_MSGID_VEHICLE_CANT_STOP:
        {
            m_bCanStop = false;
            return true;
        }
        break;

    case SNIPER2_MSGID_STOP_VEHICLE:
        {
            const Sniper2_Message_StopVehicle *pxData = static_cast<const Sniper2_Message_StopVehicle *>(pxMessage->GetData());
            if (pxData != NULL)
            {
                if (!m_bCanStop)
                {
                    m_bHasReceivedStopRequest = true;



                    ASURA_ASSERT(pxData->GetWasSentFromCode(), "Sniper2_Behaviour_Truck_Movement::HandleMessage - Receiving a stop Message when we can't stop");
                }
                if (m_bCanStop)
                {
                    if (m_eTraversalState != TRAVERSAL_STATE_STOP)
                    {
                        SwitchToTraversalState(TRAVERSAL_STATE_STOP);
                    }
                }
            }
        }
        return true;

    case SNIPER2_MSGID_START_VEHICLE:
        SwitchToTraversalState(TRAVERSAL_STATE_ON_LINK);
        return true;

    case SNIPER2_MSGID_SET_VEHICLE_MAX_SPEED:
        {
            const Sniper2_Message_SetMaxSpeed *pxMsgData = static_cast<const Sniper2_Message_SetMaxSpeed *>(pxMessage->GetData());
            if (pxMsgData != NULL)
            {
                m_fMaxVelocity = pxMsgData->GetMaxSpeed();
                if (pxMsgData->GetIsInstant())
                {
                    m_fCurrentVelocity = m_fMaxVelocity;
                }
            }
        }
        return true;

    case SNIPER2_MSGID_STOP_AT_NODE:
        {
            const Sniper2_Message_StopAtNode *pxMsgData = static_cast<const Sniper2_Message_StopAtNode *>(pxMessage->GetData());
            if (pxMsgData != NULL)
            {
                m_uStopAtNodeGuid = pxMsgData->GetNodeGuid();
            }
        }
        return true;

    default:
        return PARENT::HandleMessage(pxMessage);
    }
}













// match: 0x0147EF60
void Sniper2_Behaviour_Truck_Movement::PlayStopAnim()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_PLAY_STOP_ANIM, 0, 0, NULL);
    if (pxMessage != NULL)
    {
        pxMessage->SetToGuid(2);
        pxMessage->SetFromGuid(m_pxOurVehicle->GetGuid());
        Asura_Network::Send(pxMessage, true, true);
    }
}


// match: 0x0147F030
void Sniper2_Behaviour_Truck_Movement::PlayStartAnim()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_PLAY_START_ANIM, 0, 0, NULL);
    if (pxMessage != NULL)
    {
        pxMessage->SetToGuid(2);
        pxMessage->SetFromGuid(m_pxOurVehicle->GetGuid());
        Asura_Network::Send(pxMessage, true, true);
    }
}


















// match: 0x0147F100
void Sniper2_Behaviour_Truck_Movement::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, 0xFFFFFF00, 4, s_aszTraversalStateStrings[m_eTraversalState]);
    xTextPos.y += 15.0f;
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 1.0f, 0xFFFFFF00, 0x1004, "MovAng : %0.2f", m_fMovementAngle);
    xTextPos.y += 20.0f;
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 1.0f, 0xFFFFFF00, 0x1004, "CurrVel : %0.2f", m_fCurrentVelocity);
    xTextPos.y += 20.0f;

    Asura_ServerNode_GS2Spline *pxGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uCurrentSplineGuid);
    if (pxGS2Spline != NULL)
    {
        float fSplineLength = pxGS2Spline->GetTotalLength();
        Asura_Vector_3 xStart(Asura_Maths::ZeroVector3);
        Asura_Vector_3 xEnd(Asura_Maths::ZeroVector3);
        pxGS2Spline->GetPositionFromDistance(0.0f, xStart, NULL);
        pxGS2Spline->GetPositionFromDistance(fSplineLength, xEnd, NULL);
        Asura_DebugLineRender::AddSphere(xStart, 0.25f, 0xFF00FF00, 4, 4);
        Asura_DebugLineRender::AddSphere(xEnd, 0.25f, 0xFF00FF00, 4, 4);
    }

    if (m_uNextSplineGuid != m_uCurrentSplineGuid && m_uNextSplineGuid != ASURA_GUID_UNREGISTERED)
    {
        Asura_ServerNode_GS2Spline *pxNextGS2Spline = Asura_ServerNode_GS2Spline::FindEntity(m_uNextSplineGuid);
        if (pxNextGS2Spline != NULL)
        {
            float fSplineLength = pxNextGS2Spline->GetTotalLength();
            Asura_Vector_3 xEnd(Asura_Maths::ZeroVector3);
            pxGS2Spline->GetPositionFromDistance(fSplineLength, xEnd, NULL);
            Asura_DebugLineRender::AddSphere(xEnd, 0.25f, 0xFF0000FF, 4, 4);
        }
    }

    Asura_DebugLineRender::AddSphere(m_xFollowPoint, 0.5f, 0xFFFFFF00, 6, 4);
    Asura_Vector_3 xPos(m_pxOurVehicle->GetPosition());
    Asura_DebugLineRender::AddSphere(xPos, 0.5f, 0xFFFFFFFF, 6, 4);
    Asura_Vector_3 xCurrent(m_xTurnVectorInterpolator.GetCurrentValue());
    Asura_Vector_3 xTarget(m_xTurnVectorInterpolator.GetTargetValue());
    Asura_Vector_3 xVelocity;
    GetVehicleBrain().GetVelocity(xVelocity);
    xCurrent.Normalise();
    xTarget.Normalise();
    xVelocity.Normalise();
    Asura_DebugLineRender::AddArrow(xPos, xPos + xCurrent * 5.0f, 0xFF00FFFF, 0.125f, 0.0f);
    Asura_DebugLineRender::AddArrow(xPos, xPos + xTarget * 6.0f, 0xFFFF00FF, 0.125f, 0.0f);
    Asura_DebugLineRender::AddArrow(xPos, xPos + xVelocity * 7.0f, 0xFFFFFF00, 0.125f, 0.0f);
}
