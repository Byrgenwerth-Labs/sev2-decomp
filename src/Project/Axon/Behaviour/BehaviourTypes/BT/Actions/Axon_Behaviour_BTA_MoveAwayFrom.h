#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Behaviour_Movement;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_MoveAwayFrom: out-of-line functions in Axon_Behaviour_BTA_MoveAwayFrom.cpp (14)
// pdbx: 0x50DF, 84 bytes, vtable 0x01A152A8
class Axon_Behaviour_BTA_MoveAwayFrom : public Axon_Behaviour_BTA_Base {
public:
    enum State {
        INITIAL = 0,
        FINDING_ROUTE = 1,
        TRAVERSING_ROUTE = 2,
    };
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_MoveAwayFrom(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void SetMaximumRange(float fMaxRange);
protected:
    virtual bool Activate();
    virtual void Deactivate();
    virtual void PostLoadInitialise();
    virtual void Update(const float fTimeSlice);
    virtual void PerFrameUpdate(const float fTimeslice);
    bool UpdatePathFinding(bool bForceRepathfind);
    bool CheckRange();
    bool RePathfind(const Asura_Vector_3 &xNewPosition);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
public:
protected:
    /* 0x003C */ float m_fMaximumRangeSq;
    /* 0x0040 */ Axon_Behaviour_Movement *m_pxMovementChild;
    /* 0x0044 */ Asura_Vector_3 m_xPathfindBasePos;
    /* 0x0050 */ int m_iState;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
