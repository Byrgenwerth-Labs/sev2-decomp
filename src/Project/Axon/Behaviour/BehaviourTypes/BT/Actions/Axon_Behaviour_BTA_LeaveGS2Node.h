#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_LeaveGS2Node: out-of-line functions in Axon_Behaviour_BTA_LeaveGS2Node.cpp (6)
// pdbx: 0x50C7, 60 bytes, vtable 0x01A14F68
class Axon_Behaviour_BTA_LeaveGS2Node : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_LeaveGS2Node(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
