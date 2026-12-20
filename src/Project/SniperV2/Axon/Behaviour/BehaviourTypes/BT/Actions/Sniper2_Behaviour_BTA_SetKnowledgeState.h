#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Sniper2_Behaviour_BTA_SetKnowledgeState: out-of-line functions in Sniper2_Behaviour_BTA_SetKnowledgeState.cpp (6)
// pdbx: 0x1710E, 60 bytes, vtable 0x019CE0F8
class Sniper2_Behaviour_BTA_SetKnowledgeState : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_SetKnowledgeState(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
    static const unsigned int uMIN_CHUNK_VERSION_SUPPORTED;
};
