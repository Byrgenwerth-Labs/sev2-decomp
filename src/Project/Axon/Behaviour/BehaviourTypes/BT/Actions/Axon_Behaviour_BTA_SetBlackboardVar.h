#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_ExprSetVariable: out-of-line functions in Axon_Behaviour_BTA_SetBlackboardVar.cpp (6)
// pdbx: 0x50A4, 60 bytes, vtable 0x01A16038
class Axon_Behaviour_BTA_ExprSetVariable : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_ExprSetVariable(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// guess: Axon_Behaviour_BTA_SetVariable: out-of-line functions in Axon_Behaviour_BTA_SetBlackboardVar.cpp (6)
// pdbx: 0x513F, 60 bytes, vtable 0x01A15E80
class Axon_Behaviour_BTA_SetVariable : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_SetVariable(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
