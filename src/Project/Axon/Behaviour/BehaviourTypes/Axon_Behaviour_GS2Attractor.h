#pragma once

#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Interface.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_Brain;

// vtable: 0x01A12EC0
// pdbx: 0x4A32, 60 bytes, vtable 0x01A12EC0
class Axon_Behaviour_GS2AttractorEnRoute : public Axon_Behaviour_GS2Interface {
public:
    enum State {
        UNSET = 0,
        MOVING_TO_ATTRACTOR = 1,
        FINAL_LERPING = 2,
        FINISHED = 3,
        NUM_STATES = 4,
    };
    typedef Axon_Behaviour_GS2Interface PARENT;
    Axon_Behaviour_GS2AttractorEnRoute(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    // match: 0x018043A0
    virtual const char *GetName() const { return "GS2 Attractor En-Route"; }
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual bool Activate();
    virtual void Deactivate();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
public:
private:
    void SwitchToState(const int iState);
    /* 0x0024 */ int m_iState;
    /* 0x0028 */ float m_fDestinationOffset;
    /* 0x002C */ Asura_Vector_3 m_xTargetPosition;
    /* 0x0038 */ int m_iNumMovementAttemptsBeforeTeleport;
    static const char *s_pszStateStrings[4];
    static const unsigned int uCURRENT_CHUNK_VERSION = 5;
};

// guess: BehaviourData: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x4ECB, 24 bytes
struct BehaviourData {
    /* 0x0000 */ unsigned int m_uType;
    /* 0x0004 */ unsigned int m_uSize;
    /* 0x0008 */ unsigned int m_uCount;
    /* 0x000C */ Asura_String m_xName;
};
