#pragma once

#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Any_Type;
class Asura_Blackboard;
struct Asura_Blackboard_Var_Ref;
class Asura_Chunk_Stream;
class Asura_String;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_Brain;

// guess: Axon_Behaviour_BTD_Blackboard: out-of-line functions in Axon_Behaviour_BTD_Blackboard.cpp (13)
// pdbx: 0x4CAD, 64 bytes, vtable 0x01A1A228
class Axon_Behaviour_BTD_Blackboard : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    Axon_Behaviour_BTD_Blackboard(Axon_Brain &xBrain);
    virtual ~Axon_Behaviour_BTD_Blackboard();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual bool Activate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    Asura_Blackboard *GetBlackboard() const;
protected:
    virtual Asura_Blackboard *GetBlackboard(const unsigned int uBlackboardTemplateHashID) const;
    virtual void Update(const float fTimeslice);
    virtual bool GetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_Any_Type &xAnyType) const;
    virtual bool SetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, const Asura_Any_Type &xAnyType);
    virtual bool GetBlackboardVarName(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_String &xName) const;
private:
    /* 0x003C */ Asura_Blackboard *m_pxBlackboard;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
