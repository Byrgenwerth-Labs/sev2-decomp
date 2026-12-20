#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Behaviour_Movement;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_FollowActor: out-of-line functions in Axon_Behaviour_BTA_FollowActor.cpp (18)
// pdbx: 0x24600, 108 bytes, vtable 0x01A14BD0
class Axon_Behaviour_BTA_FollowActor : public Axon_Behaviour_BTA_Base {
public:
    enum State {
        WAITING = 0,
        INTO_MOVING_TOWARDS = 1,
        MOVING_TOWARDS = 2,
        MOVING_AWAY = 3,
        MOVING_AROUND = 4,
    };
    enum Range {
        RANGE_TOO_NEAR = 0,
        RANGE_NEAR = 1,
        RANGE_IDEAL = 2,
        RANGE_FAR = 3,
        RANGE_TOO_FAR = 4,
    };
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_FollowActor(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void SetGuidToFollow(const unsigned int uTargetActorGuid);
    unsigned int GetGuidToFollow() const;
    void SetRadii(float fInnerRadius, float fOuterRadius);
protected:
    virtual bool Activate();
    virtual void Deactivate();
    virtual void PostLoadInitialise();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void OnNewTargetActor(); // vtable +0x74
    virtual void SwitchToState(int iNextState); // vtable +0x78
    virtual bool FindInitialPath(); // vtable +0x7C
    bool GetTargetFollowPosition(Asura_Vector_3 &xPosition);
    void GetTargetLookAtPosition(Asura_Vector_3 &xPosition);
    Axon_Behaviour_BTA_FollowActor::Range GetRange() const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    void UpdateRadii();
    Axon_Behaviour_BTA_FollowActor::Range UpdateRange(const Asura_Vector_3 &xFollowObjectPosition);
    /* 0x003C */ unsigned int m_uGuidToFollow;
    /* 0x0040 */ float m_fInnerRadiusSq;
    /* 0x0044 */ float m_fOuterRadiusSq;
    /* 0x0048 */ float m_fIdealDistance;
    /* 0x004C */ float m_fIdealDelta;
    /* 0x0050 */ int m_iState;
    /* 0x0054 */ float m_fTimer;
    /* 0x0058 */ Axon_Behaviour_Movement *m_pxMovementChild;
    /* 0x005C */ Axon_Behaviour_BTA_FollowActor::Range m_eRange;
    /* 0x0060 */ Asura_Vector_3 m_xPathfindBasePos;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
