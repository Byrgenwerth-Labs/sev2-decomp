#pragma once

#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Interface.h"

class Asura_Chunk_Stream;
class Asura_Message;
class Asura_ServerNode_GS2Spline;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_Brain;

// vtable: 0x01A135A0
class Axon_Behaviour_GS2Spline : public Axon_Behaviour_GS2Interface {
public:
    enum State {
        UNSET = 0,
        FINISHED = 1,
        AM_MOVING = 2,
        SPAS_MOVING = 3,
        SPSS_MOVING = 4,
        FM_MOVING = 5,
        NUM_STATES = 6,
    };
    typedef Axon_Behaviour_GS2Interface PARENT;
    Axon_Behaviour_GS2Spline(Axon_Brain &xBrain);
    Axon_Behaviour_GS2Spline(const unsigned int uBehaviourType, Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    // match: 0x01807550
    virtual Axon_Behaviour::CanRunResult CanRun() { return CAN_RUN; }
    // match: 0x01807590
    virtual const char *GetName() const { return "GS2 Spline"; }
    // match: 0x018075D0
    virtual float GetRemainingTimeslice() { return m_fRemainingTimeslice; }
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    bool ShouldMoveExactlyToDestination() const;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual bool Activate();
    virtual void Deactivate();
    virtual void PerFrameUpdate(const float fTimeslice);
public:
private:
    void SwitchToState(const int iState);
    void ExitState(const int iCurrentState, const int iNextState);
    void EnterState(const int iState);
    float UpdateAnimMovement(const float fTimeslice);
    float UpdateSPASMovement(const float fTimeslice);
    float UpdateSPSSMovement(const float fTimeslice);
    void UpdateFreeMovement();
    void VerifyPreserveMomentumParameter(const Asura_ServerNode_GS2Spline &xLink);
    /* 0x0024 */ int m_iState;
    /* 0x0028 */ float m_fTimeInState;
    /* 0x002C */ unsigned int m_uAnimSet;
    /* 0x0030 */ int m_iTraverseMode;
    /* 0x0034 */ bool m_bPreserveMomentumPostGS2;
    /* 0x0035 */ bool m_bMoveExactlyToDestination;
    /* 0x0038 */ float m_fDestinationOffset;
    /* 0x003C */ int m_iNumMovementAttemptsBeforeTeleport;
    /* 0x0040 */ float m_fRemainingTimeslice;
    /* 0x0044 */ unsigned int m_uSplineEventIndex;
    /* 0x0048 */ float m_fAnimSetDuration;
    /* 0x004C */ Asura_Vector_3 m_xOffsetError;
    /* 0x0058 */ float m_fDistanceAlongSpline;
    /* 0x005C */ float m_fTimeAlongSpline;
    /* 0x0060 */ float m_fPrevFollowSurfaceDistance;
    /* 0x0064 */ Asura_Vector_3 m_xTargetPosition;
    /* 0x0070 */ Asura_Vector_3 m_xPrevVelocity;
    static const char *s_pszStateStrings[6];
    static const unsigned int uCURRENT_CHUNK_VERSION = 10u;
};
