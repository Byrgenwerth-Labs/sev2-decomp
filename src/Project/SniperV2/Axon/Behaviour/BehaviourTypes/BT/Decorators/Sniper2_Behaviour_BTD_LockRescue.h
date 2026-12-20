#pragma once

#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;
class Axon_Project_Brain;

// guess: Sniper2_Behaviour_BTD_LockRescue: out-of-line functions in Sniper2_Behaviour_BTD_LockRescue.cpp (9)
// pdbx: 0x16F4C, 64 bytes, vtable 0x019D0298
class Sniper2_Behaviour_BTD_LockRescue : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    Sniper2_Behaviour_BTD_LockRescue(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void Deactivate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual void Update(const float fTimeslice);
    Axon_Project_Brain &GetProjectBrain();
private:
    /* 0x003C */ unsigned int m_uActorToRescueGuid;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
