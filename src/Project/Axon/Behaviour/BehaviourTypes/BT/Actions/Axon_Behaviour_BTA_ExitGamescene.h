#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_ExitGamescene: out-of-line functions in Axon_Behaviour_BTA_ExitGamescene.cpp (6)
// pdbx: 0x5092, 60 bytes, vtable 0x01A149E0
class Axon_Behaviour_BTA_ExitGamescene : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_ExitGamescene(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
