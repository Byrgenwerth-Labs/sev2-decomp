#pragma once

#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams_BTD_ExprSetVariable;
class Axon_BehaviourParams_BTD_SetVariable;
class Axon_Brain;

// guess: Axon_Behaviour_BTD_ExprSetVariable: out-of-line functions in Axon_Behaviour_BTD_SetBlackboardVar.cpp (9)
// pdbx: 0x5367, 60 bytes, vtable 0x01A1B188
class Axon_Behaviour_BTD_ExprSetVariable : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    typedef Axon_BehaviourParams_BTD_ExprSetVariable PARAMS_TYPE;
    Axon_Behaviour_BTD_ExprSetVariable(Axon_Brain &xBrain);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual bool Activate();
    virtual void Deactivate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual void Update(const float fTimeslice);
private:
    bool EvaluateExpressionForEvent(const unsigned int uEvent);
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// guess: Axon_Behaviour_BTD_SetVariable: out-of-line functions in Axon_Behaviour_BTD_SetBlackboardVar.cpp (9)
// pdbx: 0x53B8, 60 bytes, vtable 0x01A1B000
class Axon_Behaviour_BTD_SetVariable : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    typedef Axon_BehaviourParams_BTD_SetVariable PARAMS_TYPE;
    Axon_Behaviour_BTD_SetVariable(Axon_Brain &xBrain);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual bool Activate();
    virtual void Deactivate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual void Update(const float fTimeslice);
private:
    bool SetBBVarForEvent(const unsigned int uEvent);
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
