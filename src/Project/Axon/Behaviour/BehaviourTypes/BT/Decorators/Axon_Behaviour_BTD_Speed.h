#pragma once

#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTD_Speed: out-of-line functions in Axon_Behaviour_BTD_Speed.cpp (8)
// pdbx: 0x53CC, 60 bytes, vtable 0x01A1B288
class Axon_Behaviour_BTD_Speed : public Axon_Behaviour_BTD_Base {
public:
    typedef Axon_Behaviour_BTD_Base PARENT;
    Axon_Behaviour_BTD_Speed(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual bool Activate();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    float GetSpeed() const;
protected:
    virtual void Update(const float fTimeslice);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
