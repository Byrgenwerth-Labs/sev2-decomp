#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_HasThreat.h"

class Asura_Chunk_Stream;
class Axon_Brain;
class Axon_Project_Brain;

// pdbx: 0x16FA7, 68 bytes, vtable 0x019CF928
class Sniper2_Behaviour_BTC_HasThreat : public Axon_Behaviour_BTC_HasThreat {
public:
    typedef Axon_Behaviour_BTC_HasThreat PARENT;
    Sniper2_Behaviour_BTC_HasThreat(Axon_Brain &xBrain);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
protected:
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
    virtual Axon_Project_Brain &GetActorBrain(); // vtable +0x7C
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
