#pragma once

#include "Behaviour/Axon_Behaviour.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Maths/Asura_Interpolator.h"

class Asura_Chunk_Stream;
class Asura_Message;
class Asura_ServerNode_GS2Spline;
class Asura_Vector_2;
class Asura_Vector_3;
class Sniper2_Brain_Vehicle;
class Sniper2_ServerEntity_Vehicle;

// pdbx: 0x17024, 244 bytes, vtable 0x019CB378
class Sniper2_Behaviour_Truck_Movement : public Axon_Behaviour {
public:
    enum TRAVERSAL_STATE {
        TRAVERSAL_STATE_UNSET = 0,
        TRAVERSAL_STATE_BEGIN = 1,
        TRAVERSAL_STATE_ON_LINK = 2,
        TRAVERSAL_STATE_AT_NODE = 3,
        TRAVERSAL_STATE_MOVE_TO_DESTINATION = 4,
        TRAVERSAL_STATE_WAITING = 5,
        TRAVERSAL_STATE_SLOW_DOWN_FOR_DESTINATION = 6,
        TRAVERSAL_STATE_STOP = 7,
        TRAVERSAL_STATE_MAX_STATES = 8,
    };
    enum {
        CURRENT_TRUCK_MOVE_CHUNK_VERSION = 3,
    };
    typedef Axon_Behaviour PARENT;
    Sniper2_Behaviour_Truck_Movement(Sniper2_Brain_Vehicle &xBrain);
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual bool Activate();
    virtual void Deactivate();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    void SwitchToTraversalState(Sniper2_Behaviour_Truck_Movement::TRAVERSAL_STATE eState);
    void UpdateVelocity(const float fTimeslice);
    void UpdateFollowPoint(Asura_ServerNode_GS2Spline *pxGS2Spline);
    void CalculateVelocityVector(Asura_Vector_3 &xVelocity, Asura_Vector_3 &xToPosition);
    bool FollowPointHasArrivedAtEndOfSpline(Asura_ServerNode_GS2Spline *pxGS2Spline);
    void AdjustVelocityForTurn(const float fTimeslice);
    bool ShouldStopAtNode(Asura_ServerNode_GS2Spline *pxGS2Spline);
    void UpdateMovementAngle();
    void ChooseLinkToTake(const unsigned int uSourceNodeGuid, unsigned int &uLinkGuid);
    bool UpdateThreatState();
    void CheckForSplineEvents();
    void ClearUsedSplineEventsList();
    void PlayStartAnim();
    void PlayStopAnim();
    // match: 0x0147B5B0
    Sniper2_Brain_Vehicle &GetVehicleBrain() const { return m_xBrain; }
private:
    /* 0x0024 */ Sniper2_ServerEntity_Vehicle *m_pxOurVehicle;
    /* 0x0028 */ Sniper2_Brain_Vehicle &m_xBrain;
    /* 0x002C */ Sniper2_Behaviour_Truck_Movement::TRAVERSAL_STATE m_eTraversalState;
    /* 0x0030 */ unsigned int m_uCurrentNodeGuid;
    /* 0x0034 */ unsigned int m_uCurrentSplineGuid;
    /* 0x0038 */ float m_fMaxVelocity;
    /* 0x003C */ float m_fCurrentVelocity;
    /* 0x0040 */ float m_fDistanceTraveled;
    /* 0x0044 */ float m_fDeceleration;
    /* 0x0048 */ bool m_bCloseToDestination;
    /* 0x004C */ Asura_Interpolator_RotateVector<Asura_Vector_3> m_xTurnVectorInterpolator;
    /* 0x0090 */ Asura_Vector_3 m_xFollowPoint;
    /* 0x009C */ unsigned int m_uNextSplineGuid;
    /* 0x00A0 */ float m_fMovementAngle;
    /* 0x00A4 */ bool m_bFollowPointIsOnNextSpline;
    /* 0x00A8 */ float m_fNextSplineDistanceTravelled;
    /* 0x00AC */ Sniper2_Behaviour_Truck_Movement::TRAVERSAL_STATE m_eLastTraversalState;
    /* 0x00B0 */ unsigned int m_uSplineEventIndex;
    /* 0x00B4 */ bool m_bStoppedOnLink;
    /* 0x00B8 */ Asura_Vector_3 m_xLastPosition;
    /* 0x00C4 */ bool m_bHasRequestedStopAnim;
    /* 0x00C8 */ unsigned int m_uStopAtNodeGuid;
    /* 0x00CC */ float m_fAcceleration;
    /* 0x00D0 */ bool m_bCanStop;
    /* 0x00D1 */ bool m_bHasReceivedStopRequest;
public:
    typedef Asura_Collection_LinkedList<unsigned int> SplineEventCollection;
private:
    /* 0x00D4 */ Asura_Collection_LinkedList<unsigned int> m_xSplineEventsUsedList;
    static float s_fMaxVelocity;
    static float s_fAcceleration;
    static float s_fLookAheadDistance;
    static float s_fMaxAngVelocity;
    static float s_fMaxVelocityForTurn;
    static float s_fMaxVelocityForSharpTurn;
    static float s_fMaxVelocityForMediumTurn;
    static float s_fMaxVelocityForShallowTurn;
public:
};
