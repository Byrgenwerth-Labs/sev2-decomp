#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_PlayDialogue: out-of-line functions in Axon_Behaviour_BTA_PlayDialogue.cpp (7)
// pdbx: 0x511A, 64 bytes, vtable 0x01A15880
class Axon_Behaviour_BTA_PlayDialogue : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_PlayDialogue(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    virtual void PerFrameUpdate(const float fTimeslice);
private:
    /* 0x003C */ unsigned int m_uDialogueEventHashID;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
