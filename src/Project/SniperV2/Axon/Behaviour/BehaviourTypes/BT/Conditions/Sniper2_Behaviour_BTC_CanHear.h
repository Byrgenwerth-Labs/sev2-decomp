#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;
class Axon_Project_Brain;

// guess: Sniper2_Behaviour_BTC_CanHear: out-of-line functions in Sniper2_Behaviour_BTC_CanHear.cpp (6)
// pdbx: 0x16FBA, 68 bytes, vtable 0x019CF770
class Sniper2_Behaviour_BTC_CanHear : public Axon_Behaviour_BTC_Base {
public:
    typedef Axon_Behaviour_BTC_Base PARENT;
    Sniper2_Behaviour_BTC_CanHear(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
    Axon_Project_Brain &GetActorBrain();
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
