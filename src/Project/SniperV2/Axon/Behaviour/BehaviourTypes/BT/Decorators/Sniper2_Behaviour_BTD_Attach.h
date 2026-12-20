#pragma once

#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Sniper2_Behaviour_BTD_Attach: out-of-line functions in Sniper2_Behaviour_BTD_Attach.cpp (12)
// pdbx: 0x23E1F, 68 bytes, vtable 0x019D0028
class Sniper2_Behaviour_BTD_Attach : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    Sniper2_Behaviour_BTD_Attach(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual bool Activate();
    virtual void Deactivate();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual void Update(const float fTimeslice);
    virtual bool GetAttachData(); // vtable +0x74
    virtual void PostLoadInitialise();
    bool Attach();
    bool Detach();
private:
    /* 0x003C */ unsigned int m_uObject;
    /* 0x0040 */ unsigned int m_uMarker;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
