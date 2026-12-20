#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_ServerNode_OrientedNode;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_UseGuardZone: out-of-line functions in Axon_Behaviour_BTA_UseGuardZone.cpp (12)
// pdbx: 0x5185, 76 bytes, vtable 0x01A168C0
class Axon_Behaviour_BTA_UseGuardZone : public Axon_Behaviour_BTA_Base {
public:
    enum State {
        WAITING_FOR_GUARD_ZONE = 0,
        WAITING_FOR_GUARD_POINT = 1,
        WAITING_AT_GUARD_POINT = 2,
        MOVING_TO_GUARD_POINT = 3,
    };
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_UseGuardZone(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
protected:
    virtual bool Activate();
    virtual void Deactivate();
    virtual void PostLoadInitialise();
    virtual void Update(const float fTimeslice);
    virtual void SwitchToState(int iNextState, Asura_ServerNode_OrientedNode *pxGP); // vtable +0x74
    bool StartMoving(const Asura_ServerNode_OrientedNode *pxGP);
    void StopMoving();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    /* 0x003C */ unsigned int m_uGuardZoneGuid;
    /* 0x0040 */ unsigned int m_uGuardPointGuid;
    /* 0x0044 */ int m_iState;
    /* 0x0048 */ float m_fWaitTimer;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
