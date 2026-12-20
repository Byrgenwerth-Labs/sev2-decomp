#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_LookAt: out-of-line functions in Axon_Behaviour_BTA_LookAt.cpp (11)
// pdbx: 0x234AE, 80 bytes, vtable 0x01A150F0
class Axon_Behaviour_BTA_LookAt : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_LookAt(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void SetAbsolutePosition(const Asura_Vector_3 &);
    void SetAbsoluteTolerance(const float);
    void SetExitOnAlignment(const bool);
protected:
    virtual bool Activate();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    virtual bool GetLookAtPosition(Asura_Vector_3 &xPosition) const; // vtable +0x74
    void UpdateLookDirection(const Asura_Vector_3 &xLookAtPosition, float fTolerance, bool bExitOnAlignment);
    bool GetTolerance(float &fTolerance) const;
    bool GetExitOnAlignment(bool &bExit);
private:
    /* 0x003C */ Asura_Vector_3 m_xAbsolutePosition;
    /* 0x0048 */ float m_fAbsoluteTolerance;
    /* 0x004C */ int m_iExitOnAlignment;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
