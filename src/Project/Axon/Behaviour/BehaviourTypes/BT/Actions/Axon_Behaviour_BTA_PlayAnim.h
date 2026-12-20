#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_PlayAnim: out-of-line functions in Axon_Behaviour_BTA_PlayAnim.cpp (9)
// pdbx: 0x5107, 68 bytes, vtable 0x01A156D8
class Axon_Behaviour_BTA_PlayAnim : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_PlayAnim(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual bool Activate();
    virtual void Deactivate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    /* 0x003C */ unsigned int m_uAnimTemplateSequenceID;
    /* 0x0040 */ bool m_bWaitForAnimCompletion;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
