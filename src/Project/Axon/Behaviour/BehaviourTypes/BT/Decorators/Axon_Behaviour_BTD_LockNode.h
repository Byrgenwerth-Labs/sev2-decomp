#pragma once

#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTD_LockNode: out-of-line functions in Axon_Behaviour_BTD_LockNode.cpp (10)
// pdbx: 0x537B, 64 bytes, vtable 0x01A1A910
class Axon_Behaviour_BTD_LockNode : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    Axon_Behaviour_BTD_LockNode(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual bool Activate();
    virtual void Deactivate();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual void Update(const float fTimeslice);
    virtual bool GetNodeGuid(); // vtable +0x74
    void LockNode(bool bLock);
private:
    /* 0x003C */ unsigned int m_uNodeGuid;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
