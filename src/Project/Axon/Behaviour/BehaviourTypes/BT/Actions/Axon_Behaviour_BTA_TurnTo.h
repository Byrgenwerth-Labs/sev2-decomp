#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_TurnTo: out-of-line functions in Axon_Behaviour_BTA_TurnTo.cpp (13)
// pdbx: 0x4BFF, 84 bytes, vtable 0x01A16328
class Axon_Behaviour_BTA_TurnTo : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_TurnTo(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    void SetAbsolutePosition(const Asura_Vector_3 &);
    void SetAbsoluteTolerance(const float);
    void SetExitOnAlignment(const bool);
    void SetFlattenToLocalSpace(const bool);
protected:
    virtual bool Activate();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual float OrientateToPosition(Asura_Vector_3 xPositionToTurnTo); // vtable +0x74
    virtual float OrientateToDirection(Asura_Vector_3 xDirectionToTurnTo); // vtable +0x78
    bool GetTurnToPosition(Asura_Vector_3 &xPosition) const;
    bool GetTolerance(float &fTolerance);
    bool GetExitOnAlignment(bool &bExit);
    bool GetFlattenToLocalSpace();
private:
    /* 0x003C */ Asura_Vector_3 m_xAbsolutePosition;
    /* 0x0048 */ float m_fAbsoluteTolerance;
    /* 0x004C */ int m_iExitOnAlignment;
    /* 0x0050 */ int m_iFlattenToLocalSpace;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
