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
class Sniper2_ServerVehicle_Tank;

// vtable: 0x019CAF48
// pdbx: 0x23E23, 304 bytes, vtable 0x019CAF48
class Sniper2_Behaviour_Tank_Movement : public Axon_Behaviour {
public:
    enum TRAVERSAL_STATE {
        TRAVERSAL_STATE_UNSET = 0,
        TRAVERSAL_STATE_BEGIN = 1,
        TRAVERSAL_STATE_ON_LINK = 2,
        TRAVERSAL_STATE_SLOW_DOWN_FOR_DESTINATION = 3,
        TRAVERSAL_STATE_AT_NODE = 4,
        TRAVERSAL_STATE_WAITING = 5,
        TRAVERSAL_STATE_MOVE_TO_DESTINATION = 6,
        TRAVERSAL_STATE_STOP_TO_SHOOT_THREAT = 7,
        TRAVERSAL_STATE_TURN_TO_THREAT = 8,
        TRAVERSAL_STATE_TURN_BACK_TO_ROUTE = 9,
        TRAVERSAL_STATE_STOP = 10,
        TRAVERSAL_STATE_AT_END = 11,
        TRAVERSAL_STATE_MAX_STATES = 12,
    };
    enum TURN_MOVEMENT_STATE {
        TURN_MOVEMENT_ACCELERATING = 0,
        TURN_MOVEMENT_CONSTANT = 1,
        TURN_MOVEMENT_DECCELERATING = 2,
    };
    enum {
        CURRENT_TANK_CHUNK_VERSION = 5,
    };
    typedef Axon_Behaviour PARENT;
    Sniper2_Behaviour_Tank_Movement(Sniper2_Brain_Vehicle &xBrain);
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual bool Activate();
    virtual void Deactivate();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    void SetShouldTurnToFaceMGThreat(bool bVal);
protected:
    void SwitchToTraversalState(Sniper2_Behaviour_Tank_Movement::TRAVERSAL_STATE eState);
    void ChooseLinkToTake(const unsigned int uSourceNodeGuid, unsigned int &uLinkGuid);
    void UpdateFollowPoint(Asura_ServerNode_GS2Spline *pxGS2Spline);
    void UpdateVelocityDueToAcceleration(const float fTimeslice);
    void CalculateVelocityVector(Asura_Vector_3 &xVelocity);
    bool FollowPointHasArrivedAtEndOfSpline(Asura_ServerNode_GS2Spline *pxGS2Spline);
    bool ShouldStopAtNode(Asura_ServerNode_GS2Spline *pxGS2Spline);
    void AdjustVelocityForTurn(const float fTimeslice);
    void UpdateAngVelocityForTurn(const float fTimeslice);
    void UpdateThreatStatus();
    void CheckForSplineEvents();
    // match: 0x014735E0
    Sniper2_Brain_Vehicle &GetVehicleBrain() const { return m_xBrain; }
    void BuildSplineEvents();
    void ClearUsedSplineEventsList();
    bool NodeHasNoSpline(unsigned int uNodeGuid) const;
    void PlayStopAnim();
    void PlayStartAnim();
private:
    /* 0x0024 */ Sniper2_ServerVehicle_Tank *m_pxOurVehicle;
    /* 0x0028 */ Sniper2_Brain_Vehicle &m_xBrain;
    /* 0x002C */ unsigned int m_uCurrentNodeGuid;
    /* 0x0030 */ Sniper2_Behaviour_Tank_Movement::TRAVERSAL_STATE m_eTraversalState;
    /* 0x0034 */ unsigned int m_uCurrentSplineGuid;
    /* 0x0038 */ float m_fCurrentPositionOnSpline;
    /* 0x003C */ float m_fDistanceTraveled;
    /* 0x0040 */ Asura_Vector_3 m_xFollowPoint;
    /* 0x004C */ float m_fCurrentVelocity;
    /* 0x0050 */ float m_fDeceleration;
    /* 0x0054 */ Asura_Interpolator_RotateVector<Asura_Vector_3> m_xTurnVectorInterpolator;
    /* 0x0098 */ unsigned int m_uNextSplineGuid;
    /* 0x009C */ float m_fAngVelocity;
    /* 0x00A0 */ Asura_Vector_3 m_xAccelUntilDir;
    /* 0x00AC */ Asura_Vector_3 m_xDeccelFromDir;
    /* 0x00B8 */ Sniper2_Behaviour_Tank_Movement::TURN_MOVEMENT_STATE m_eTurnMovementState;
    /* 0x00BC */ Asura_Vector_3 m_xTurnDir;
    /* 0x00C8 */ bool m_bShouldTurnToThreat;
    /* 0x00CC */ Asura_Vector_3 m_xTurnDirection;
    /* 0x00D8 */ bool m_bCloseToDestination;
    /* 0x00DC */ float m_fMaxVelocity;
    /* 0x00E0 */ bool m_bThreatIsTurretThreat;
    /* 0x00E4 */ Asura_Vector_3 m_xLastDirection;
    /* 0x00F0 */ Asura_Vector_3 m_xLastPosition;
public:
    typedef Asura_Collection_LinkedList<unsigned int> SplineEventCollection;
private:
    /* 0x00FC */ Asura_Collection_LinkedList<unsigned int> m_xSplineEventsUsedList;
    /* 0x011C */ unsigned int m_uStopAtNodeGuid;
    /* 0x0120 */ bool m_bTurnToFaceMGThreat;
    /* 0x0124 */ float m_fAcceleration;
    /* 0x0128 */ unsigned int m_uForcedLinkToTakeGuid;
    /* 0x012C */ bool m_bCanStop;
    /* 0x012D */ bool m_bHasReceivedStopRequest;
    static float s_fLookAheadDistance;
    static float s_fMaxVelocity;
    static float s_fAcceleration;
    static float s_fMaxVelocityForTurn;
    static float s_fMaxAngVelocity;
    static float s_fAngVelocityAcceleration;
public:
};

// match: 0x014A4700
inline void Sniper2_Behaviour_Tank_Movement::SetShouldTurnToFaceMGThreat(bool bVal) { m_bTurnToFaceMGThreat = bVal; }
