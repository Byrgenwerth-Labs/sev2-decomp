#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Brain;


































// vtable: 0x01A16B38
class Axon_Behaviour_BTA_Wander : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_Wander(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void Deactivate();
    const Asura_Vector_3 &GetCentralWanderPos() const;
    float GetWanderRange() const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    enum State {
        WAITING_AT_POSITION = 0,
        MOVING_TO_POSITION = 1,
        MOVING_INTO_RANGE = 2,
    };
protected:
    virtual void PostLoadInitialise();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void SetWaitAtPositionTimer(); // vtable +0x74
    virtual void SwitchToState(int iNextState); // vtable +0x78
    virtual bool StartWanderMove(); // vtable +0x7C
    virtual bool StartMoveIntoRange(); // vtable +0x80
    // match: 0x01826A20
    virtual void StartWaitAtPosition() { SetWaitAtPositionTimer(); } // vtable +0x84
    float GetWaitAtPositionTimer() const;
    bool GetIsInRange() const;
    int GetState() const;
private:
    void UpdateIsInRange();
    /* 0x003C */ Asura_Vector_3 m_xCentralWanderPosition;
    /* 0x0048 */ float m_fWanderRange;
    /* 0x004C */ float m_fMinWaitTime;
    /* 0x0050 */ float m_fMaxWaitTime;
    /* 0x0054 */ int m_iState;
    /* 0x0058 */ float m_fStateTimer;
    /* 0x005C */ float m_fWaitAtPositionTimer;
    union {
        /* 0x0060 */ unsigned int m_uWanderFlags;
        struct {
            /* 0x0060:0 */ unsigned int m_bInRange : 1;
            /* 0x0060:1 */ unsigned int _UNUSED : 31;
        };
    };
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};
