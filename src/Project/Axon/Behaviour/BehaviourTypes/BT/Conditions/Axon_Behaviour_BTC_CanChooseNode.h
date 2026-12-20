#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// pdbx: 0x4C4B, 72 bytes, vtable 0x01A17B48
class Axon_Behaviour_BTC_CanChooseNode : public Axon_Behaviour_BTC_Base {
public:
    typedef Axon_Behaviour_BTC_Base PARENT;
    Axon_Behaviour_BTC_CanChooseNode(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool DoCheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
private:
    bool ChooseNode(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
    /* 0x0044 */ unsigned int m_uCachedResultGuid;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
